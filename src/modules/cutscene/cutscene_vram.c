// cutscene_vram.c: the cutscene's model draw and the saved VRAM rectangles, 0x8013BA20-0x8013BF60,
// Cutscene_DrawModel_8013BA20 .. Cutscene_FadeSavedVramRects_8013BD8C in address order (6 functions). One of the
// developers' original files, recovered from the link layout: 3 nop words of padding after
// Cutscene_SetPrimFlags_8013B940 end the object before it; it runs to the end of the module's code, where the data
// begins (build/tu-map/bns.tsv). Every object starts 16-aligned here, so only 1 of its function starts could begin
// an object unseen (16-aligned, no padding before it); it shows nothing either way, so it is one file as far as the
// layout shows. The file name is ours: no string in the module names a source file. One setting builds the whole
// file: GCC 2.8.1 -O2 -G0 -mhard-float with gas, pinned for each of its functions
// (tools/compiler_assignments.json).
#include "ctx.h"
#include "roomgrid.h"
#include "cutscene.h"
#include "tag24.h"
#include "game.h"

#define _get_mode(dfe, dtd, tpage) ((0xe1000000)|((dtd)?0x0200:0)|((dfe)?0x0400:0)|((tpage)&0x9ff))

#define getTPage(tp, abr, x, y) ((((tp)&0x3)<<7)|(((abr)&0x3)<<5)|(((y)&0x100)>>4)|(((x)&0x3ff)>>6)|(((y)&0x200)<<2))

typedef struct UnkBA20Sub {
    s8 pad0[8];
    u16 colourCount;                    // colours to light
} UnkBA20Sub;

typedef struct UnkBA20 {
    UnkBA20Sub *model;                  // model header
    CVECTOR *colours;                   // CVECTOR colours lit into the scratchpad
    void *prims;                        // polygon list
} UnkBA20;

typedef struct UnkBA20Arg3 {
    u16 uvOffset;                       // see CutDrawParams.uvOffset
    u16 clutOffset;                     // see CutDrawParams.clutOffset
    u8 emitFlags;                       // see CutDrawParams.emitFlags
} UnkBA20Arg3;

typedef struct ScratchBA20 {
    CVECTOR cols[0xF0];
    u16 fogScale;                       // scratchpad draw block +0x3C0
    u16 fogStart;                       // scratchpad draw block +0x3C2
    u16 clutOffset;                     // scratchpad draw block +0x3C4
    u16 uvOffset;                       // scratchpad draw block +0x3C6
    s8 pad3C8[0x3F4 - 0x3C8];
    u8 emitFlags;                       // scratchpad draw block +0x3F4
} ScratchBA20;

typedef struct {
    u8 tag[3];
    u8 len;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 w, h;
} Sprt;

typedef struct {
    u8 tag[3];
    u8 len;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 w, h;
} Tile;

typedef struct {
    u8 tag[3];
    u8 len;
    u32 code;
} Tpage;

extern s32 D_8013C850_savedVramRectCount;
extern CutRect D_8013C820_savedVramRects[];
extern Game D_800EC410_game;
extern CutRect D_8013C810_vramStripRect;
extern u8 *D_800EC414_gamePrim;

extern void Model_EmitPrims_800180D8(void *, void *, void *);
extern void StoreImage(CutRect *, u32 *);
extern void LoadImage(CutRect *, u32 *);
extern void SetDrawMove(u8 *, CutRect *, s32, s32);
extern void SetDrawStp(u8 *, s32);

static inline void addp(void *ot, void *p) { u32 t = getaddr24(ot); setaddr24(ot, (u32)p << 8); setaddr24m(p, t); }

static inline void addq(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24m(p, t); }

void Cutscene_DrawModel_8013BA20(void *ot, void *verts, UnkBA20 *obj, UnkBA20Arg3 *params) {
    ScratchBA20 *s;
    CVECTOR *src;
    void *p;
    s32 i;
    UnkBA20 *a;

    a = obj;
    s = (ScratchBA20 *)0x1F800000;
    p = a->prims;
    src = a->colours;

    for (i = 0; i < a->model->colourCount; i++) {
        gte_ldirv(0x1000, 0, 0);
        gte_ldrgb(&src[i]);
        gte_cc();
        gte_strgb(&s->cols[i]);
    }

    s->fogScale = D_800EC060_roomGrid.fogScale;
    s->fogStart = D_800EC060_roomGrid.fogStart;
    s->uvOffset = params->uvOffset;
    s->clutOffset = params->clutOffset;
    s->emitFlags = params->emitFlags;
    Model_EmitPrims_800180D8(ot, p, verts);
}

void Cutscene_SaveRestoreVram_8013BAF0(s32 restore) {
    u32 *p = (u32 *)0x80196000;
    s32 i;

    D_8013C850_savedVramRectCount = 6;

    if (restore == 0) {
        i = 0;
        do {
            StoreImage(&D_8013C820_savedVramRects[i], p);
            p += D_8013C820_savedVramRects[i].w * D_8013C820_savedVramRects[i].h / 2;
            i++;
        } while (i < D_8013C850_savedVramRectCount);
    } else {
        i = 0;
        do {
            LoadImage(&D_8013C820_savedVramRects[i], p);
            p += D_8013C820_savedVramRects[i].w * D_8013C820_savedVramRects[i].h / 2;
            i++;
        } while (i < D_8013C850_savedVramRectCount);
    }
}

s32 Cutscene_VramRectCount_8013BBFC(void) {
    return 6;
}

CutRect *Cutscene_GetVramRect_8013BC04(s32 idx) {
    return &D_8013C820_savedVramRects[idx];
}

// No caller: SetDrawMove of the six 64-wide rects D_8013C820_savedVramRects into draw-area columns i * 64 (y = draw offset), then SetDrawStp(1).
void Cutscene_DrawSavedVramRects_8013BC18(void) {
    u8 *prim;
    CutRect r;
    s32 i;

    prim = D_800EC410_game.prim;
    r = D_8013C810_vramStripRect;
    r.y = D_800EC410_game.db[D_800EC410_game.bufIdx].draw.ofs[1];

    for (i = 0; i < D_8013C850_savedVramRectCount; i++) {
        r.x = i << 6;
        SetDrawMove(prim, &r, D_8013C820_savedVramRects[i].x, D_8013C820_savedVramRects[i].y);
        addp(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, prim);
        prim += 0x18;
    }

    SetDrawStp(prim, 1);
    addp(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, prim);
    D_800EC410_game.prim = prim + 0xC;
}

// No caller: six 64x256 semi-transparent SPRTs from the D_8013C820_savedVramRects rects with grey fade - 0x7F, then a subtractive full-screen tile of 2 * fade - 0xFF; returns via D_800EC414_gamePrim.
void Cutscene_FadeSavedVramRects_8013BD8C(u32 *ot, s32 fade) {
    Sprt *sp;
    Tpage *tp;
    Tile *t;
    u8 *p;
    s32 i;
    s32 c;
    CutRect *tx;
    s16 xx;

    c = (fade & 0xFF) * 2 - 0xFF;
    p = D_800EC414_gamePrim;
    tx = D_8013C820_savedVramRects;

    for (i = 0; i < D_8013C850_savedVramRectCount; i++) {
        sp = (Sprt *)p;
        sp->len = 4;
        sp->code = 0x66;
        sp->r0 = fade - 0x7F;
        sp->g0 = fade - 0x7F;
        sp->b0 = fade - 0x7F;
        sp->x0 = i << 6;
        sp->y0 = 0;
        sp->u0 = tx[i].x % 256;
        sp->v0 = 0;
        sp->w = 0x40;
        sp->h = 0x100;
        addq(ot, sp);
        tp = (Tpage *)(p + sizeof(Sprt));
        xx = tx[i].x / 256 * 256;
        tp->len = 1;
        tp->code = _get_mode(0, 1, getTPage(2, 1, xx, tx[i].y));
        addq(ot, tp);
        p += sizeof(Sprt) + sizeof(Tpage);

    }

    t = (Tile *)(tp + 1);
    t->len = 3;
    t->code = 0x62;

    if ((s16)c < 0) {
        c = 0;
    }

    t->w = 0x180;
    t->r0 = c;
    t->g0 = c;
    t->b0 = c;
    t->x0 = 0;
    t->y0 = 0;
    t->h = 0x100;
    addq(ot, t);
    tp = (Tpage *)(t + 1);
    tp->len = 1;
    tp->code = 0xE1000354;
    addq(ot, tp);
    D_800EC414_gamePrim = (u8 *)t; // the tile itself, not the end of the tpage after it (no caller)
}
