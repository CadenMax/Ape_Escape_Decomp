#include "ctx.h"
#include "tag24.h"
#include "game.h"

typedef struct {
    u8 tag[3], len;
    u32 mode;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    u16 w, h;
} ModeSprite;

extern Game D_800EC410_game;
extern ModeSprite *D_800EC414_gamePrim;

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }
extern MATRIX D_800E7980_viewMatrix;
extern s16 D_800E798E_viewMatrixM21;
extern u32 D_80137868_groundScroll;
extern u8 D_80137980_groundModel[];
extern u8 D_800E7DC0_projVerts[];

extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);
extern void RoomModel_ProjectTurned_800162B4(u8 *, u8 *);
extern void RoomModel_Draw_80017F1C(u32 *, u8 *, u8 *, s32);

// Scrolling ground: a 16x16 grid of the ground model in the y=0 plane, every
// tile's z moved by 0x40 per frame (wrapping at 0x400), plus one 384x128 sprite
// (the sky: the blue, cloudy band above the horizon, seen in PCSX-Redux, in-game tests round 14) at the back of the ordering table whose y follows the
// view matrix and whose u scrolls with the frame counter.
void Title_DrawBackground_8013654C(void) {
    SVECTOR *v;
    ModeSprite *p;
    s32 i;
    s32 j;
    s32 y;
    s16 t;

    v = (SVECTOR *)0x1F8003C8;
    SetRotMatrix(&D_800E7980_viewMatrix);
    SetTransMatrix(&D_800E7980_viewMatrix);
    D_80137868_groundScroll += 0x40;
    if (D_80137868_groundScroll > 0x400) {
        D_80137868_groundScroll -= 0x400;
    }

    for (j = 0; j < 16; j++) {
        for (i = 0; i < 16; i++) {
            v->vx = (i - 8) * 0x400;
            v->vy = 0;
            v->vz = D_80137868_groundScroll + (j + 0x38) * 0x400;
            RoomModel_ProjectTurned_800162B4(D_80137980_groundModel, D_800E7DC0_projVerts);
            RoomModel_Draw_80017F1C(D_800EC410_game.ot + 0x40, D_800E7DC0_projVerts, D_80137980_groundModel, 0);
        }
    }

    p = D_800EC414_gamePrim;
    y = 8 - (s16)(D_800E798E_viewMatrixM21 / 18);
    if (y >= -0x80) {
        if (y > 0) t = 0; else t = y;
    } else {
        t = -0x80;
    }

    {
        s32 c;
        c = *(u8 *)&D_800EC410_game.frame;
        p->len = 5;
        p->code = 0x65;
        p->clut = 0x3F58;
        p->mode = 0xE10002AC;
        *(s32 *)&p->x = t << 16;
        *(s32 *)&p->w = 0x800180;
        *(u16 *)&p->u = (0xFF - c) | 0x4000;
    }

    addp(D_800EC410_game.ot + 0xFFF, p);
    p++;
    D_800EC410_game.prim = p;
}
