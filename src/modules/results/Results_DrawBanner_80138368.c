#include "ctx.h"
#include "game.h"

typedef struct {
    u8 tag[3], len;
    u32 mode;
    u8 r, g, b, code;
    s16 x, y;
    u16 uv;
    u16 clut;
    s16 w, h;
} TpSprt;

extern Game D_800EC410_game;
extern TpSprt *D_800EC414_gamePrim;
extern s32 D_80139B04;
extern s32 Save_StageStatus_80096660(s32);
extern void Results_DrawFrame_80138254(s32, s32, s32, s32);
static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }

void Results_DrawBanner_80138368(void) {
    TpSprt *p = D_800EC410_game.prim;
    u32 *ot = D_800EC410_game.ot;
    u16 uv, clut;
    s32 mode;
    s32 r;

    if (D_80139B04 == 0) {
        D_80139B04 = 1;
    }

    mode = D_800EC410_game.gameMode;
    r = Save_StageStatus_80096660(D_800EC410_game.stage);
    p->len = 5;
    p->code = 0x67;
    p->x = 0x1E;
    p->y = 0x1E;
    p->w = 0x100;
    p->h = 0x20;
    p->mode = 0xE1000238;
    switch (mode) {
    case 0xC:
        if (r >= 2) {
            uv = 0x2000;
            clut = 0x3FA7;
        } else {
            uv = 0;
            clut = 0x3F67;
        }
        break;
    case 0x14:
        uv = 0x4000;
        clut = 0x3F27;
        break;
    }

    p->uv = uv;
    p->clut = clut;
    addp(ot, p);
    p++;
    D_800EC414_gamePrim = p;
    Results_DrawFrame_80138254(0x18, 0x16, 0x110, 0x30);
}
