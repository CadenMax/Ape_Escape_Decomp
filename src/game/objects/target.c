// target.c: the target table (D_800F52B0_targets: 32 position pointers that monkeys and enemies add,
// searched by the Slingshot lock-on), 0x8007CDC0-0x8007D148, Target_Clear .. Target_DrawMarkers in
// address order. One of the developers' original files, recovered from the link layout: nop padding
// closes the text on both sides (3 words after Gadget_SetShown, 2 before DebugMenu_Reset at 0x8007D150);
// no data of its own (build/tu-map/main.tsv).
#include "ctx.h"
#include "game.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} PTag;

// A flat triangle with the tag as a bitfield (the marker drawn over each target).
typedef struct {
    u32 addr:24;
    u32 len:8;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
    s16 x2, y2;
} PolyF3x;

// One draw buffer seen from its ordering table: ot[1]'s tag, then the rest of the buffer (0x4078 bytes).
typedef struct {
    PTag ot;
    u8 pad4[0x4074];
} OtTagEntry;

extern Game D_800EC410_game;
extern PolyF3x *D_800EC414_gamePrim;
extern SVECTOR *D_800F52B0_targets[32];
extern u8 D_800E7980_viewMatrix[];

extern s32 VectorNormalSS(SVECTOR *, SVECTOR *);
extern s32 Vec_Length_80046638(s32 arg0, s32 arg1, s32 arg2);
extern void SetRotMatrix(void *);
extern void SetTransMatrix(void *);
extern void RotTransPers(void *, DVECTOR *, DVECTOR *, DVECTOR *);

void Target_Clear_8007CDC0(void) {
    s32 *p;
    s32 i;
    char *base;

    i = 0x1F;
    base = (char *)D_800F52B0_targets;
    p = (s32 *)(base + 0x7C);
    do {
        *p = 0;
        i -= 1;
        p--;
    } while (i >= 0);
}

s32 Target_Add_8007CDE8(void *target) {
    s32 i;

    for (i = 0; i < 32; i++) {
        if (D_800F52B0_targets[i] != 0) {
            continue;
        }

        D_800F52B0_targets[i] = target;
        return i;
    }

    return -1;
}

void Target_Remove_8007CE24(s32 target) {
    SVECTOR **p;
    s32 i;

    i = 0;
    p = D_800F52B0_targets;
    do {
        if (*p == (SVECTOR *)target) {
            *p = 0;
        }

        i++;
        p++;
    } while (i < 32);
}

SVECTOR *Target_FindAlongDir_8007CE5C(VECTOR *pos, SVECTOR *ref, s32 limit) {
    SVECTOR v;
    s32 i;
    s32 d;
    s32 best;
    s32 idx;
    SVECTOR **tbl;

    i = 0;
    best = 0x40000000;
    idx = -1;
    tbl = D_800F52B0_targets;
    // goto loop: as a for/do-while loop, loop.c strength-reduces tbl[i] into a walking pointer; needed for the byte match
loop:
    if (tbl[i] != 0) {
        v.vx = tbl[i]->vx - pos->vx;
        v.vy = tbl[i]->vy - pos->vy;
        v.vz = tbl[i]->vz - pos->vz;
        d = VectorNormalSS(&v, &v);
        if (Vec_Length_80046638(v.vx - ref->vx, (v.vy - ref->vy) >> 1, v.vz - ref->vz) < limit && d < best) {
            // do/while(0): shifts register allocation priority (best/idx get s2/s3); needed for the byte match
            do {
                best = d;
            } while (0);

            idx = i;
        }
    }

    i++;
    if (i < 32) goto loop;

    if (idx != -1) {
        return D_800F52B0_targets[idx];
    }

    return 0;
}

void Target_DrawMarkers_8007CFB4(void) {
    DVECTOR scr[2];
    PolyF3x *poly;
    OtTagEntry *entries;
    s32 i;
    s32 idx;
    s32 x;
    s32 y;

    poly = D_800EC410_game.prim;
    SetRotMatrix(D_800E7980_viewMatrix);
    SetTransMatrix(D_800E7980_viewMatrix);

    for (i = 0; i < 0x20; i++) {
        if (D_800F52B0_targets[i] != 0) {
            RotTransPers(D_800F52B0_targets[i], &scr[0], &scr[1], &scr[1]);
            poly->len = 4;
            poly->code = 0x20;
            poly->r0 = 0xFF;
            poly->g0 = 0;
            poly->b0 = 0;
            x = scr[0].vx;
            y = scr[0].vy;
            poly->x0 = x;
            poly->y0 = y;
            poly->x1 = x - 8;
            poly->y1 = y - 8;
            poly->x2 = x + 8;
            poly->y2 = y - 8;
            idx = D_800EC410_game.bufIdx;
            entries = (OtTagEntry *)&D_800EC410_game.db[0].ot[1];
            poly->addr = entries[idx].ot.addr;
            entries[D_800EC410_game.bufIdx].ot.addr = (u32)poly;
            poly++;
        }
    }

    D_800EC414_gamePrim = poly;
}
