#include "ctx.h"
#include "game.h"

typedef struct {
    s16 x, y, w, h;
} Rect;

typedef struct {
    u32 addr:24, len:8;
} Tag;

typedef struct {
    Tag ot[4096];
    u8 pad[0x78];
} DrawBuf;

extern Game D_800EC410_game;
extern void func_8002B3A0(void *, Rect *, s32, s32);

// Copies the 16x64 VRAM rect at x 0x3D0 + index * 16 to (0x3C0, 0) through the OT. Called by Player_UpdateEyes_80067B50 and Briefing_Screen.
void Player_SetEyeTexture_80067C68(s32 index) {
    u8 *p = D_800EC410_game.prim;
    Rect rect;
    DrawBuf *buf;
    Tag *ot;

    rect.x = (index << 4) + 0x3D0;
    rect.y = 0;
    rect.w = 16;
    rect.h = 64;
    buf = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    ot = &buf->ot[4095];
    func_8002B3A0(p, &rect, 0x3C0, 0);
    addPrim24(ot, p);
    p += 24;
    D_800EC410_game.prim = p;
}
