#include "ctx.h"
#include "game.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} PTag;

typedef struct {
    u32 addr:24;
    u32 len:8;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
    s16 x2, y2;
} PolyF3x;

typedef struct {
    PTag ot;
    u8 pad4[0x4074];
} UnkEntry;

extern Game D_800EC410_game;
extern PolyF3x *D_800EC414_gamePrim;
extern void *D_800F52B0_targets[32];
extern u8 D_800E7980_viewMatrix[];

extern void func_8002FB20(void *);
extern void func_8002FB50(void *);
extern void func_80031350(void *, DVECTOR *, DVECTOR *, DVECTOR *);

void Target_DrawDebug_8007CFB4(void) {
    DVECTOR sp10[2];
    PolyF3x *poly;
    UnkEntry *entries;
    s32 i;
    s32 idx;
    s32 x;
    s32 y;

    poly = D_800EC410_game.prim;
    func_8002FB20(D_800E7980_viewMatrix);
    func_8002FB50(D_800E7980_viewMatrix);
    for (i = 0; i < 0x20; i++) {
        if (D_800F52B0_targets[i] != 0) {
            func_80031350(D_800F52B0_targets[i], &sp10[0], &sp10[1], &sp10[1]);
            poly->len = 4;
            poly->code = 0x20;
            poly->r0 = 0xFF;
            poly->g0 = 0;
            poly->b0 = 0;
            x = sp10[0].vx;
            y = sp10[0].vy;
            poly->x0 = x;
            poly->y0 = y;
            poly->x1 = x - 8;
            poly->y1 = y - 8;
            poly->x2 = x + 8;
            poly->y2 = y - 8;
            idx = D_800EC410_game.bufIdx;
            entries = (UnkEntry *)&D_800EC410_game.db[0].ot[1];
            poly->addr = entries[idx].ot.addr;
            entries[D_800EC410_game.bufIdx].ot.addr = (u32)poly;
            poly++;
        }
    }
    D_800EC414_gamePrim = poly;
}
