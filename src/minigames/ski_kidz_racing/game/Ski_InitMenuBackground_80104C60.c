#include "ctx.h"

typedef struct {
    s16 x, y, w, h;
} Rect;

typedef struct {
    Rect disp;
    Rect screen;
    u8 isinter;
    u8 isrgb24;
    u8 pad0;
    u8 pad1;
} DispEnv;

typedef struct {
    u8 b[0x5C];
} DrawEnv;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 w, h;
} Tile;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 w, h;
} Sprt;

typedef struct {
    u32 b[3];
} DrMode;

typedef struct {
    Sprt s[24];
} SprtSet;

typedef struct {
    s16 r0, g0, b0, r1, g1, b1;
} ColPair;

extern DispEnv D_80179C58_dispEnvs[2];
extern DrawEnv D_80179C80_drawEnvs[2];
extern Tile D_8016F268_menuBgPanelTiles[2];
extern Tile D_80141E10_menuBgEdgeTiles[2];
extern SprtSet D_8015EE68_menuBgSprites[2];
extern DrMode D_8016F240_menuBgDrawModes[2];
extern s32 D_801383C4_menuBgColors[];
extern u16 D_8014040C_options;
extern u16 D_801403F8_raceFlags;

extern void func_80127EB8(DispEnv *, s32, s32, s32, s32);
extern void func_80127DF8(DrawEnv *, s32, s32, s32, s32);
extern void func_801280B8(Tile *);
extern void func_80127FD8(void *, s32);
extern void func_80128098(Sprt *);
extern void func_80128008(void *, s32);
extern u16 func_80127EF8(s32, s32, s32, s32);
extern void func_80128148(DrMode *, s32, s32, s32, s32);
extern void func_80125560(Rect *, s32, s32);
extern void func_801251F4(s32);
extern void func_801254A0(Rect *, u16 *);

static inline u32 mk(u32 a, u32 b) { return a | b; }
void Ski_InitMenuBackground_80104C60(s16 theme) {
    Rect r;
    u16 clut[16];
    Rect r2;
    s16 i;
    s16 x;
    s16 y;
    s16 j;
    Sprt *s;
    Tile *t;
    Tile *t2;
    ColPair *c;
    s32 dr;
    s32 dg;
    s32 db;
    s32 r0;
    s32 g0;
    u32 b0;

    func_80127EB8(&D_80179C58_dispEnvs[0], 0, 0, 0x140, 0x100);
    func_80127EB8(&D_80179C58_dispEnvs[1], 0, 0x100, 0x140, 0x100);
    func_80127DF8(&D_80179C80_drawEnvs[0], 0, 0x100, 0x140, 0x100);
    func_80127DF8(&D_80179C80_drawEnvs[1], 0, 0, 0x140, 0x100);
    D_80179C58_dispEnvs[0].screen.y = D_80179C58_dispEnvs[1].screen.y = 0x10;
    D_80179C58_dispEnvs[0].screen.h = D_80179C58_dispEnvs[1].screen.h = 0x100;
    for (i = 0; i < 2; i++) {
        t = &D_8016F268_menuBgPanelTiles[i];
        func_801280B8(t);
        t2 = &D_80141E10_menuBgEdgeTiles[i];
        t->x0 = 0xC;
        t->w = 0xB8;
        t->y0 = 0;
        t->h = 0x100;
        t->r0 = 0;
        t->g0 = 0;
        t->b0 = 0x60;
        func_801280B8(t2);
        func_80127FD8(t2, 1);
        s = D_8015EE68_menuBgSprites[i].s;
        t2->x0 = 0xC4;
        t2->w = 6;
        t2->g0 = 0x40;
        t2->y0 = 0;
        t2->h = 0x100;
        t2->r0 = 0;
        t2->b0 = 0x20;
        for (y = 0; y < 0x100; y += 0x20) {
            for (x = -0x34; x < 0x140; x += 0x40) {
                func_80128098(s);
                func_80127FD8(s, 0);
                func_80128008(s, 1);
                s->w = 0x40;
                s->h = 0x20;
                s->u0 = 0xC0;
                s->x0 = x;
                s->y0 = y;
                s->v0 = 0;
                s->clut = 0x78E3;
                s++;
                if (x + 0x40 < 0xC4) {
                    x = 0x84;
                }
            }
        }
        func_80128148(&D_8016F240_menuBgDrawModes[i], 0, 0, func_80127EF8(0, 0, 0x280, 0), 0);
    }
    if ((D_8014040C_options & 0x4000) && !(D_801403F8_raceFlags & 0x400)) {
        theme += 2;
        r.x = 0x1A0;
        r.y = 0x1E3;
        r.w = 0x10;
        r.h = 1;
    } else {
        r.x = 0x190;
        r.y = 0x1E3;
        r.w = 0x10;
        r.h = 1;
    }
    func_80125560(&r, 0x230, 0x1E3);
    func_801251F4(0);
    for (i = 0; i < 5; i++) {
        { s32 *tb = D_801383C4_menuBgColors; s32 k = i * 3; c = (ColPair *)&tb[theme * 15 + k]; }
        r0 = c->r0;
        g0 = (u16)c->g0;
        b0 = (u16)c->b0;
        dr = c->r1 - r0;
        dg = c->g1 - c->g0;
        db = c->b1 - c->b0;
        for (j = 0; j < 15; j++) {
            { s32 pa, pb; pa += pb; pb += pa; pa += pb; pb += pa; pa += pb; pb += pa; pa += pb; pb += pa; pa += pb; pb += pa; pa += pb; pb += pa; }
            { s32 _k = 2; u16 v = (((r0 + dr * j / 14) & 0xF8) >> 3) | ((((g0 + dg * j / 14) & 0xF8) << _k) | 0x8000) | (((b0 + db * j / 14) & 0xF8) << 7); clut[j] = v; }
        }
        clut[j] = 0;
        r2.x = i * 16 + 0x180;
        r2.y = 0x1E3;
        r2.w = 0x10;
        r2.h = 1;
        func_801254A0(&r2, clut);
        func_801251F4(0);
    }
}
