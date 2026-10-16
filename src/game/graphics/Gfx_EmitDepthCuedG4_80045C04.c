#include "ctx.h"
#include "roomgrid.h"
#include "tag24.h"
#include "game.h"

// gte_ldsxy3_n (include/gte_extra.h): SXY0, SXY2, SXY1 from general registers with hazard nops between

typedef struct {
    s32 sxy;
    s16 z;
    s16 pad;
} SV;

typedef struct {
    CVECTOR cols[0x80];
    SV v[4];
    u8 pad220[0x88];
    s32 n0;
    s32 n1;
    s32 z;
    u8 ci[4];
} Scr;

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

extern Game D_800EC410_game;

// gte_lddp_n (include/gte_extra.h): IR0 load after the lwc2 $6 of gte_ldrgb3 -- the original's assembler put a
// hazard nop between the two when nothing was scheduled there
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((x) >= (hi) + 1 ? (hi) : (x)))

// emits a POLY_G4 (or a POLY_G3 when one half is back-facing, NCLIP) from 4 scratchpad screen vertices, vertex colours from the scratchpad colour array (CVECTOR cols[], indexed by ci[]), depth-cued (DPCT) by D_800EC060_roomGrid +0x24/+0x28; called 3 times from RoomGrid_Draw_80043AAC
void Gfx_EmitDepthCuedG4_80045C04(void) {
    Scr *s = (Scr *)0x1F800000;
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
