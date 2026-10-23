// room_area_tail.c: the room's ground and grid, the tail of their original file (room_area.c): the
// depth-cued G4 emitter and the area mask at a point, 0x80045C04-0x8004635C, Gfx_EmitDepthCuedG4 ..
// Room_AreaMaskAt in address order. The link layout shows one original file from Room_SetAreaBoxes at
// 0x800433A0 to here (nop padding on both sides: 2 words after DebugMenu_MonParamsChanged, 1 before
// Math_AngleXZ at 0x80046360, no boundary in between); it is split in two only because no single
// assembler setting of this build reproduces both halves: Gfx_EmitDepthCuedG4 needs MASPSX,
// Gfx_EmitDepthCuedGT4 needs GNU as. This half builds with 2.8.1 -O2 -G0 and MASPSX.
#include "ctx.h"
#include "roomgrid.h"
#include "tag24.h"
#include "game.h"

// gte_ldsxy3_n (include/gte_extra.h): SXY0, SXY2, SXY1 from general registers with hazard nops between

// A projected vertex: screen xy and a halfword depth.
typedef struct {
    s32 sxy;
    s16 z;
    s16 pad;
} ProjVertS16;

// The scratchpad (0x1F800000) as Gfx_EmitDepthCuedG4_80045C04 uses it.
typedef struct {
    CVECTOR cols[0x80];
    ProjVertS16 v[4];
    u8 pad220[0x88];
    s32 n0;
    s32 n1;
    s32 z;
    u8 ci[4];
} DepthCuedG4Scratch;

// A POLY_G4 packet.
typedef struct {
    u8 tag[3], len;
    u8 r0, g0, b0, code;
    s32 xy0;
    u32 c1;
    s32 xy1;
    u32 c2;
    s32 xy2;
    u32 c3;
    s32 xy3;
} PolyG4;

// An area box of the room file (section type 8).
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 sx;
    s16 sy;
    s16 sz;
    u16 flags;
    s16 pad;
} AreaBox;

// The room's area boxes D_800B4DF0_areaBoxes: a count and the entries.
typedef struct {
    s32 count;
    AreaBox *items;
} AreaBoxList;

extern Game D_800EC410_game;
extern AreaBoxList D_800B4DF0_areaBoxes;

// gte_lddp_n (include/gte_extra.h): IR0 load after the lwc2 $6 of gte_ldrgb3 -- the original's assembler put a
// hazard nop between the two when nothing was scheduled there
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((x) >= (hi) + 1 ? (hi) : (x)))

// emits a POLY_G4 (or a POLY_G3 when one half is back-facing, NCLIP) from 4 scratchpad screen vertices, vertex colours from the scratchpad colour array (CVECTOR cols[], indexed by ci[]), depth-cued (DPCT) by D_800EC060_roomGrid +0x24/+0x28; called 3 times from RoomGrid_Draw_80043AAC
void Gfx_EmitDepthCuedG4_80045C04(void) {
    DepthCuedG4Scratch *s = (DepthCuedG4Scratch *)0x1F800000;
    u32 *ot;
    s32 k;

    gte_ldsxy3_n(s->v[0].sxy, s->v[1].sxy, s->v[2].sxy);
    gte_nclip();
    gte_stopz(&s->n0);
    gte_ldsxy0(s->v[3].sxy);
    gte_nclip();
    gte_stopz(&s->n1);
    k = ((s->n0 >> 31) & 2) | (s->n1 > 0);
    switch (k) {
    case 0:
        s->z = MAX(s->v[0].z, s->v[1].z);
        s->z = MAX(s->z, s->v[2].z);
        s->z = s->z > s->v[3].z ? s->z >> 2 : s->v[3].z >> 2;
        ((PolyG4 *)D_800EC410_game.prim)->xy0 = s->v[0].sxy;
        ((PolyG4 *)D_800EC410_game.prim)->xy1 = s->v[1].sxy;
        ((PolyG4 *)D_800EC410_game.prim)->xy2 = s->v[2].sxy;
        ((PolyG4 *)D_800EC410_game.prim)->xy3 = s->v[3].sxy;
        s->z = CLAMP(s->z, 0, 0xFFF);
        { u32 *o = D_800EC410_game.db[D_800EC410_game.bufIdx].ot; addPrim24m(&o[s->z], D_800EC410_game.prim); }
        s->z = ((s->z - D_800EC060_roomGrid.fogStart) * D_800EC060_roomGrid.fogScale) >> 12;
        s->z = CLAMP(s->z, 0, 0x1000);
        gte_ldrgb3(&s->cols[s->ci[0]], &s->cols[s->ci[1]], &s->cols[s->ci[2]]);
        gte_lddp_n(s->z);
        gte_dpct();
        gte_strgb3(&((PolyG4 *)D_800EC410_game.prim)->r0, &((PolyG4 *)D_800EC410_game.prim)->c1, &((PolyG4 *)D_800EC410_game.prim)->c2);
        gte_ldrgb(&s->cols[s->ci[3]]);
        gte_dpcs();
        gte_strgb(&((PolyG4 *)D_800EC410_game.prim)->c3);
        ((PolyG4 *)D_800EC410_game.prim)->len = 8;
        ((PolyG4 *)D_800EC410_game.prim)->code = 0x38;
        D_800EC410_game.prim = (PolyG4 *)D_800EC410_game.prim + 1;
        return;
    case 1:
        s->z = MAX(s->v[0].z, s->v[1].z);
        s->z = s->z > s->v[2].z ? s->z >> 2 : s->v[2].z >> 2;
        ((PolyG4 *)D_800EC410_game.prim)->xy0 = s->v[0].sxy;
        ((PolyG4 *)D_800EC410_game.prim)->xy1 = s->v[1].sxy;
        ((PolyG4 *)D_800EC410_game.prim)->xy2 = s->v[2].sxy;
        s->z = CLAMP(s->z, 0, 0xFFF);
        { u32 *o = D_800EC410_game.db[D_800EC410_game.bufIdx].ot; addPrim24m(&o[s->z], D_800EC410_game.prim); }
        s->z = ((s->z - D_800EC060_roomGrid.fogStart) * D_800EC060_roomGrid.fogScale) >> 12;
        s->z = CLAMP(s->z, 0, 0x1000);
        gte_ldrgb3(&s->cols[s->ci[0]], &s->cols[s->ci[1]], &s->cols[s->ci[2]]);
        gte_lddp_n(s->z);
        gte_dpct();
        gte_strgb3(&((PolyG4 *)D_800EC410_game.prim)->r0, &((PolyG4 *)D_800EC410_game.prim)->c1, &((PolyG4 *)D_800EC410_game.prim)->c2);
        ((PolyG4 *)D_800EC410_game.prim)->len = 6;
        ((PolyG4 *)D_800EC410_game.prim)->code = 0x30;
        D_800EC410_game.prim = (PolyG4 *)((u8 *)D_800EC410_game.prim + 0x1C);
        return;

    case 2:
        s->z = MAX(s->v[1].z, s->v[2].z);
        s->z = s->z > s->v[3].z ? s->z >> 2 : s->v[3].z >> 2;
        ((PolyG4 *)D_800EC410_game.prim)->xy0 = s->v[1].sxy;
        ((PolyG4 *)D_800EC410_game.prim)->xy1 = s->v[2].sxy;
        ((PolyG4 *)D_800EC410_game.prim)->xy2 = s->v[3].sxy;
        s->z = CLAMP(s->z, 0, 0xFFF);
        { u32 *o = D_800EC410_game.db[D_800EC410_game.bufIdx].ot; { u32 _t = getaddr24(&o[s->z]); setaddr24m(&o[s->z], (u32)D_800EC410_game.prim << 8); setaddr24(D_800EC410_game.prim, _t); } }
        gte_ldrgb3(&s->cols[s->ci[1]], &s->cols[s->ci[2]], &s->cols[s->ci[3]]);
        s->z = ((s->z - D_800EC060_roomGrid.fogStart) * D_800EC060_roomGrid.fogScale) >> 12;
        s->z = CLAMP(s->z, 0, 0x1000);
        gte_lddp(s->z);
        gte_dpct();
        gte_strgb3(&((PolyG4 *)D_800EC410_game.prim)->r0, &((PolyG4 *)D_800EC410_game.prim)->c1, &((PolyG4 *)D_800EC410_game.prim)->c2);
        ((PolyG4 *)D_800EC410_game.prim)->len = 6;
        ((PolyG4 *)D_800EC410_game.prim)->code = 0x30;
        D_800EC410_game.prim = (PolyG4 *)((u8 *)D_800EC410_game.prim + 0x1C);
        return;

    }
}

#undef MAX
#undef CLAMP

s32 Room_AreaMaskAt_8004628C(s32 x, s32 y, s32 z, s32 arg3) {
    s32 i;
    s32 result;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 count;
    AreaBox *p;

    result = 0;
    count = D_800B4DF0_areaBoxes.count;
    p = D_800B4DF0_areaBoxes.items;

    for (i = 0; i < count; i++) {
        dx = p->x - x;
        dy = p->y - y;
        dz = p->z - z;

        if (dx < 0) {
            dx = -dx;
        }

        if (dy < 0) {
            // dy takes -dx here (in the original code, byte-identical)
            dy = -dx;
        }

        if (dz < 0) {
            dz = -dz;
        }

        if (dx < p->sx && dy < p->sy && dz < p->sz) {
            result |= p->flags;
        }

        p++;
    }

    if (result == 0) {
        result = 0xFFFF;

        if (arg3 == 0) {
            result = 0x8000;
        }
    }

    return result;
}
