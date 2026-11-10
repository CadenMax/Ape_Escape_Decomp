// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_LoadImage
#define DECLARES_D_80179C58_dispEnvs
#define DECLARES_D_80179C80_drawEnvs
#include "ctx.h"
#include "libgpu.h"
#include "ski.h"

// Declared as returning void and taking p as u16 * (Sony's declaration in libgpu.h: int LoadImage(RECT *rect, u32 *p)):
// the shipped code in this file needs it.
extern void LoadImage(RECT *, u16 *);

// Declared as `DISPENV D_80179C58_dispEnvs[2]` (ski.h declares `DISPENV D_80179C58_dispEnvs[]`): the shipped code in
// this file needs it.
DISPENV D_80179C58_dispEnvs[2];

// Declared as `DRAWENV D_80179C80_drawEnvs[2]` (ski.h declares `DRAWENV D_80179C80_drawEnvs[]`): the shipped code in
// this file needs it.
DRAWENV D_80179C80_drawEnvs[2];

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
s32 D_801383C4_menuBgColors[] = {
    16253034, 4718775, 7864448, 13107312, 4718792, 7864448, 5243135, 4718704, 6291568, 0, 0, 0, 2097176, 40, 0,
    16253034, 4718775, 7864448, 4784133, 2621524, 6881382, 5243135, 4718704, 6291568, 3801224, 2621485, 6881382,
    2097176, 40, 0, 16253034, 5243063, 8912960, 13107312, 5243080, 8912960, 5243135, 5242992, 8912960, 0, 0, 0,
    2097176, 40, 0, 16253034, 5243063, 8912960, 4784133, 3670100, 7864352, 5243135, 5242992, 8912960, 3801224,
    2621485, 6291472, 2097176, 40, 0,
};

// Data other files use too (declared in their headers), defined in the file that owns it.
TILE D_80141E10_menuBgEdgeTiles[2];
SPRT D_8015EE68_menuBgSprites[2][24];
DR_MODE D_8016F240_menuBgDrawModes[2];
TILE D_8016F268_menuBgPanelTiles[2];

typedef struct {
    s16 r0, g0, b0, r1, g1, b1;
} ColPair;

static inline u32 mk(u32 a, u32 b) { return a | b; }
void Ski_InitMenuBackground_80104C60(s16 theme) {
    RECT r;
    u16 clut[16];
    RECT r2;
    s16 i;
    s16 x;
    s16 y;
    s16 j;
    SPRT *s;
    TILE *t;
    TILE *tile;
    ColPair *c;
    s32 dr;
    s32 dg;
    s32 db;
    s32 r0;
    s32 g0;
    u32 b0;

    SetDefDispEnv(&D_80179C58_dispEnvs[0], 0, 0, 0x140, 0x100);
    SetDefDispEnv(&D_80179C58_dispEnvs[1], 0, 0x100, 0x140, 0x100);
    SetDefDrawEnv(&D_80179C80_drawEnvs[0], 0, 0x100, 0x140, 0x100);
    SetDefDrawEnv(&D_80179C80_drawEnvs[1], 0, 0, 0x140, 0x100);
    D_80179C58_dispEnvs[0].screen.y = D_80179C58_dispEnvs[1].screen.y = 0x10;
    D_80179C58_dispEnvs[0].screen.h = D_80179C58_dispEnvs[1].screen.h = 0x100;

    for (i = 0; i < 2; i++) {
        t = &D_8016F268_menuBgPanelTiles[i];
        SetTile(t);
        tile = &D_80141E10_menuBgEdgeTiles[i];
        t->x0 = 0xC;
        t->w = 0xB8;
        t->y0 = 0;
        t->h = 0x100;
        t->r0 = 0;
        t->g0 = 0;
        t->b0 = 0x60;
        SetTile(tile);
        SetSemiTrans(tile, 1);
        s = D_8015EE68_menuBgSprites[i];
        tile->x0 = 0xC4;
        tile->w = 6;
        tile->g0 = 0x40;
        tile->y0 = 0;
        tile->h = 0x100;
        tile->r0 = 0;
        tile->b0 = 0x20;

        for (y = 0; y < 0x100; y += 0x20) {
            for (x = -0x34; x < 0x140; x += 0x40) {
                SetSprt(s);
                SetSemiTrans(s, 0);
                SetShadeTex(s, 1);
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

        SetDrawMode(&D_8016F240_menuBgDrawModes[i], 0, 0, GetTPage(0, 0, 0x280, 0), 0);
    }

    if ((D_8014040C_options & SKI_OPTION_EVERY_COURSE_WON) && !(D_801403F8_raceFlags & SKI_RACE_MATCH_RACE)) {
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

    MoveImage(&r, 0x230, 0x1E3);
    DrawSync(0);

    for (i = 0; i < 5; i++) {
        { s32 *tb = D_801383C4_menuBgColors; s32 k = i * 3; c = (ColPair *)&tb[theme * 15 + k]; }
        r0 = c->r0;
        g0 = (u16)c->g0;
        b0 = (u16)c->b0;
        dr = c->r1 - r0;
        dg = c->g1 - c->g0;
        db = c->b1 - c->b0;

        for (j = 0; j < 15; j++) {
            // dead block (pa/pb never read): its register pressure keeps 0x8000 in the loop
            // instead of hoisted; needed for the byte match
            { s32 pa, pb; pa += pb; pb += pa; pa += pb; pb += pa; pa += pb; pb += pa; pa += pb; pb += pa; pa += pb; pb += pa; pa += pb; pb += pa; }
            { s32 _k = 2; u16 v = (((r0 + dr * j / 14) & 0xF8) >> 3) | ((((g0 + dg * j / 14) & 0xF8) << _k) | 0x8000) | (((b0 + db * j / 14) & 0xF8) << 7); clut[j] = v; }
        }

        clut[j] = 0;
        r2.x = i * 16 + 0x180;
        r2.y = 0x1E3;
        r2.w = 0x10;
        r2.h = 1;
        LoadImage(&r2, clut);
        DrawSync(0);
    }
}
