#include "ctx.h"
#include "game.h"

typedef struct {
    u32 tag;
    u32 tpage;                          // GP0 0xE1 draw-mode word
    u32 rgbc;                           // grey level + GP0 code 0x66 (textured sprite)
    u32 xy;                             // screen position (x 0xA4, y 0x70)
    u32 uvClut;                         // u 0xA0, v 0 or 0x20 (frame bit 3), CLUT 0x7CED (Sony SPRT u0,v0,clut word)
    u32 wh;                             // size (w 0x38, h 0x20)
} Prim8013;

typedef struct {
    u32 unk0;
    u32 ot1;                            // ordering-table entry 1 (OtBuf.ot[1])
    u8 unk8[0x4070];
} OtBuf8013;

extern Game D_800EC410_game;

// First-person view while riding the tank: adds one textured sprite (0x38 x 0x20 at 0xA4,0x70) whose grey level pulses with the frame counter.
void SpecterFactory_TankFirstPersonSprite_8013D058(void) {
    Prim8013 *p;
    OtBuf8013 *ot;
    s32 t;
    s32 g;
    s32 f;

    f = D_800EC410_game.frame;
    t = f & 0x1F;
    g = f & 8;

    if (t >= 0x10) {
        t = 0x1F - t;
    }

    t = (t << 3) + 0x60;
    p = D_800EC410_game.prim;
    ot = (OtBuf8013 *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    ((u8 *)p)[3] = 5;
    p->tpage = 0xE100021B;
    p->rgbc = (t << 16) | (t << 8) | t | 0x66000000;
    p->xy = 0x7000A4;
    p->wh = 0x200038;
    p->uvClut = (g << 10) | 0x7CED00A0;
    p->tag = (p->tag & 0xFF000000) | (ot->ot1 & 0xFFFFFF);
    ot->ot1 = (ot->ot1 & 0xFF000000) | ((u32)p & 0xFFFFFF);
    D_800EC410_game.prim = p + 1;
}
