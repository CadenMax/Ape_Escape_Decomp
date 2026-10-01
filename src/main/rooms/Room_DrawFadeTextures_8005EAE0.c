#include "ctx.h"
#include "game.h"

typedef struct {
    s16 x, y, w, h;
} Rect;

typedef struct {
    s16 x, y;
    s16 pad[2];
} Pos;

typedef struct {
    u8 pad[0x30];
    u16 fadeDepthStart;                 // OT depth of the first fade layer
    u16 fadeDepthEnd;                   // OT depth of the last fade layer
} Info;

typedef struct {
    u32 ot[4096];
    u8 pad[0x78];
} DrawBuf;

extern Game D_800EC410_game;
extern Rect D_800A5AE8_fadeTexMoveRect;
extern u8 *D_800EC414_gamePrim;
extern Pos D_800B9990_fadeTexRects[];
extern void func_8002B3A0(void *, Rect *, s32, s32);

static inline void addp1(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24(ot, (u32)p << 8); setaddr24(p, t); }
static inline void addp3(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24(ot, (u32)p << 8); setaddr24m(p, t); }
static inline void addp5(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }
static inline void addp7(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24m(p, t); }
static inline void addpu(void *ot, void *p) { u32 t = getaddr24(ot); setaddr24(ot, (u32)p << 8); setaddr24(p, t); }

// Draws the 7 faded copies made by Room_BuildFadeTextures_8005E81C for rect n into the OT at depths spread between the level header's unk30 and unk32 (depth fog layers). Called by Hud_Draw when levelHeader->unk2A != 0.
void Room_DrawFadeTextures_8005EAE0(s32 n) {
    u8 *p = D_800EC410_game.prim;
    Rect r = D_800A5AE8_fadeTexMoveRect;
    u32 a = ((Info *)D_800EC410_game.levelHeader)->fadeDepthStart;
    u32 b = ((Info *)D_800EC410_game.levelHeader)->fadeDepthEnd;
    s32 i;
    u32 k;
    u32 v;
    s32 t;
    DrawBuf *bufs;
    DrawBuf *buf;
    u32 *ot;

    r.x = 0x270;
    r.y = (n << 5) + 0x180;
    func_8002B3A0(p, &r, D_800B9990_fadeTexRects[n].x, D_800B9990_fadeTexRects[n].y);
    buf = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    ot = &buf->ot[4095];
    addp1(ot, p);
    p += 24;
    for (i = 0; i < 7; i++) {
        r.x = (i % 4) * 16 + 0x240;
        t = (i / 4) * 128 + 0x100;
        r.y = (n << 5) + t;
        func_8002B3A0(p, &r, D_800B9990_fadeTexRects[n].x, D_800B9990_fadeTexRects[n].y);
        v = (s32)(i * (b - a)) / 6 + a;
        k = 0x1000;
        if (v < 0x1001)
            k = v;
        bufs = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        addpu((u8 *)bufs + (k << 2), p);
        p += 24;
    }
    D_800EC414_gamePrim = p;
}
