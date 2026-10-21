#include "ctx.h"
#include "sprt.h"

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect;

typedef struct {
    u32 tag;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 code;
    s16 x0;
    s16 y0;
    s16 w;
    s16 h;
} Tile;

typedef struct {
    Sprt spr;
    u8 pad14[2];
    s16 tpage;                          // POLY_FT4 tpage
    u8 pad18[0x10];
} E40;

typedef struct {
    Tile t0;
    Tile t1;
    Sprt spr;
    u8 drawMode[0xC];                   // DR_MODE with a texture window
    u8 texWindow[0xC];                  // DR_TWIN
    E40 e[2];
} Panel;

extern u8 *D_801403FC_terrainPrimBufs;
extern Panel D_80177F00_skyPanels[];
extern u8 *Ski_Alloc_8011F054(s32);
extern void Ski_Fatal_8011F598(void);
extern void SetTile(Tile *);
extern void SetSprt(Sprt *);
extern void SetShadeTex(Sprt *, s32);
extern void SetDrawMode(u8 *, s32, s32, s32, Rect *);
extern void SetTexWindow(u8 *, Rect *);
extern void SetPolyFT4(Sprt *);
extern void SetSemiTrans(Sprt *, s32);
extern s32 GetTPage(s32, s32, s32, s32);

void Ski_InitSky_80119E10(void) {
    Rect r;
    s16 i;
    s16 j;
    Panel *p;
    Sprt *s;
    Sprt *e;

    if (D_801403FC_terrainPrimBufs == 0) {
        D_801403FC_terrainPrimBufs = Ski_Alloc_8011F054(0xA900);
        if (D_801403FC_terrainPrimBufs == 0) {
            Ski_Fatal_8011F598();
        }
    }

    for (i = 0; i < 4; i++) {
        p = &D_80177F00_skyPanels[i];
        SetTile(&p->t0);
        s = &p->spr;
        p->t0.x0 = 0;
        p->t0.w = 0x140;
        p->t1 = p->t0;
        p->t0.r0 = 0x80;
        p->t0.g0 = 0xE8;
        p->t0.b0 = 0xF8;
        p->t1.r0 = 0xE4;
        p->t1.g0 = 0xFC;
        p->t1.b0 = 0xFC;
        SetSprt(s);
        SetShadeTex(s, 1);
        p->spr.u0 = 0xC0;
        p->spr.v0 = 0xC0;
        p->spr.clut = 0x7824;
        p->spr.x0 = 0;
        p->spr.w = 0x140;
        r.x = 0xC0;
        r.y = 0xC0;
        r.w = 0x40;
        r.h = 0x40;
        SetDrawMode(p->drawMode, 0, 0, 0x15, &r);
        r.x = 0;
        r.y = 0;
        r.w = 0x100;
        r.h = 0x100;
        SetTexWindow(p->texWindow, &r);

        for (j = 0; j < 2; j++) {
            e = &p->e[j].spr;
            SetPolyFT4(e);
            SetShadeTex(e, 1);
            SetSemiTrans(e, 0);
            p->e[j].tpage = GetTPage(1, 0, 0x200, 0);
            p->e[j].spr.clut = 0x7A18;
        }
    }
}
