#include "ctx.h"
#include "galaxymonkey.h"
#include "game.h"
#include "tag24.h"

typedef struct {
    u8 tag[3], len;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
    s16 x2, y2;
    s16 x3, y3;
    s16 x4, y4;
    u32 pad;
} LineF5;

typedef struct {
    u8 tag[3], len;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
} LineF2;

typedef struct {
    u8 tag[3], len;
    u32 code;
} Mode;

extern Game D_800EC410_game;
extern GalaxyPointer D_8013FD70_howToPointer;
extern GalaxyPowerUp D_8013FD30_powerUps[5];
extern s32 D_8013FD74_howToPointerState;
extern s16 D_8013FD36_powerUp0Kind;
extern u8 D_8013EF30_strMove[];
extern u8 D_8013EF38_strLeftStick[];
extern u8 D_8013EF44_strShoot[];
extern u8 D_8013EF4C_strRightStick[];
extern u8 D_8013EF58_strPowerUp[];

extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);
extern void GalaxyMonkey_SetTextPalette_80138390(s32);
extern void GalaxyMonkey_DrawText_801383A8(s32, s32, u8 *, s32);

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }

void GalaxyMonkey_HowToDrawLabels_8013D228(void) {
    u8 *prim = D_800EC410_game.prim;
    s32 i;
    s32 j;
    s32 x, y;
    s32 s, c;

    if (D_8013FD70_howToPointer.state != 0) {
        x = D_8013FD70_howToPointer.x;
        y = D_8013FD70_howToPointer.y;
        for (i = 0; i < 3; i++) {
            LineF5 *p = (LineF5 *)prim;
            s = func_8002FB70((D_800EC410_game.frame + i * 2) << 5) >> 7;
            c = func_8002FC40((D_800EC410_game.frame + i * 2) << 5) >> 7;
            p->len = 7;
            *(u32 *)&p->r0 = (i + 2) << 13;
            p->code = 0x4C;
            p->x4 = p->x0 = x + c;
            p->y4 = p->y0 = y + s;
            p->x1 = x - s;
            p->y1 = y + c;
            p->x2 = x - c;
            p->y2 = y - s;
            p->pad = 0x55555555;
            p->x3 = x + s;
            p->y3 = y - c;
            p->code |= 2;
            addp(D_800EC410_game.ot, p);
            prim += sizeof(LineF5);
        }
    }
    D_800EC410_game.prim = prim;
    if (D_800EC410_game.frame <= 0x680) {
        for (j = 0; j < 3; j++) {
            if (j == 2) {
                if (D_8013FD30_powerUps[0].kind == 0) {
                    continue;
                }
                x = D_8013FD70_howToPointer.powerUp.v.x;
                y = D_8013FD70_howToPointer.powerUp.v.y;
            } else {
                y = 0xBE;
                if (j == 0) {
                    x = 0x94;
                } else {
                    x = 0xEC;
                }
            }
            *(u32 *)&((LineF2 *)prim)->r0 = 0xA000;
            ((LineF2 *)prim)->len = 3;
            ((LineF2 *)prim)->code = 0x42;
            if (j == 1) {
                ((LineF2 *)prim)->x0 = x + 0x20;
            } else {
                ((LineF2 *)prim)->x0 = x - 0x20;
            }
            ((LineF2 *)prim)->y0 = y - 0x20;
            ((LineF2 *)prim)->x1 = x;
            ((LineF2 *)prim)->y1 = y;
            { u32 *ot = D_800EC410_game.ot; do { u32 _t = getaddr24(ot); setaddr24m(ot, (u32)prim << 8); setaddr24(prim, _t); } while (0); }
            prim += sizeof(LineF2);
        }
        ((Mode *)prim)->len = 1;
        ((Mode *)prim)->code = 0xE1000220;
        addp(D_800EC410_game.ot, prim);
        prim += sizeof(Mode);
        D_800EC410_game.prim = prim;
        GalaxyMonkey_SetTextPalette_80138390(2);
        GalaxyMonkey_DrawText_801383A8(0x40, 0x94, D_8013EF30_strMove, 0x808080);
        GalaxyMonkey_DrawText_801383A8(0x1C, 0x88, D_8013EF38_strLeftStick, 0x808080);
        GalaxyMonkey_DrawText_801383A8(0x10E, 0x94, D_8013EF44_strShoot, 0x808080);
        GalaxyMonkey_DrawText_801383A8(0xEA, 0x88, D_8013EF4C_strRightStick, 0x808080);
        if (D_8013FD74_howToPointerState == 3 && D_8013FD36_powerUp0Kind != 0) {
            GalaxyMonkey_DrawText_801383A8(x - 0x40, y - 0x2C, D_8013EF58_strPowerUp, 0x808080);
        }
    }
}
