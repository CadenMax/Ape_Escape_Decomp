#include "ctx.h"
#include "game.h"

typedef struct {
    u8 tag[3], len;
    u32 mode, color;
    s16 x, y;
    u8 u, v;
    u16 clut, w, h;
} Packet;

extern Game D_800EC410_game;

// Animated 16x16 alarm-clock icon (frame >> 3 picks one of 8 cells) that
// Hud_Draw and Pause_Run draw next to the stage clock (Hud_DrawTime) in timed
// stages (seen in PCSX-Redux, in-game tests round 14).
void Hud_DrawClockIcon_8005FCC4(s32 x, s32 y, s32 frame) {
    Packet *p = D_800EC410_game.prim;
    u32 *ot = &D_800EC410_game.db[D_800EC410_game.bufIdx].otTerm;

    frame >>= 3;
    p->len = 5;
    ((u8 *)&p->color)[3] = 0x65;
    p->x = x;
    p->mode = 0xE100021D;
    p->y = y;
    p->u = (frame % 4) * 16 + 80;
    p->v = ((frame % 8) / 4) * 16 - 32;
    p->w = 16;
    p->h = 16;
    p->clut = 0x7CB7;
    addPrim24(ot, p);
    p++;
    D_800EC410_game.prim = p;
}
