#include "ctx.h"
#include "roomgrid.h"



typedef struct {
    u32 flags;
    u16 nframes;
    u8 pad6[6];
    u16 tblofs;
    u16 count;
} ModelHdr;

typedef struct {
    ModelHdr *hdr;
    u32 *colors;
    u8 *prims;
    u8 padC[0xC];
    u16 frame;
} Model;

typedef struct {
    u32 cols[0xF0];
    u16 fogScale;                       // copy of D_800EC060_roomGrid.fogScale for the prim emitters
    u16 fogStart;                       // copy of D_800EC060_roomGrid.fogStart
    u16 unk3C4;                         // clut offset the emitters add to textured prims (0 here)
    u16 unk3C6;
    s8 pad3C8[0x3F4 - 0x3C8];
    u8 unk3F4;                          // emit flags the prim emitters test (arg3 here)
} Scratch;

extern void Model_EmitPrims_800180D8(void *, u8 *, void *);

// gte_strgb_r (include/gte_extra.h): SWC2 RGB2 through a register operand, no memory clobber

void RoomModel_Draw_80017F1C(void *ot, void *verts, Model *m, s32 emitFlags) {
    Scratch *s;
    ModelHdr *h;
    u8 *prims;
    u32 *a;
    u32 *b;
    u32 c;
    u32 k;
    u16 f;
    s32 i;
    s32 n;

    prims = m->prims;
    h = m->hdr;
    s = (Scratch *)0x1F800000;
    ((Scratch *)0x1F800000)->unk3F4 = emitFlags;
    s->unk3C6 = 0;
    s->unk3C4 = 0;

    if (h->flags & 0x100000) {
        u16 *tbl = (u16 *)((u32 *)h + h->tblofs);
        u32 fr = m->frame;

        if (h->flags & 0x2000) {
            k = fr;
        } else {
            k = tbl[fr + 1];
        }

        f = k >> 12;
        a = &m->colors[f * h->count];

        if (f == h->nframes - 1) {
            b = m->colors;
        } else {
            b = &a[h->count];
        }

        k &= 0xFFF;
        n = h->count;
        for (i = 0; i < n; i++) {
            c = *b;
            gte_ldRGB(*a);
            { u32 t; t = (c << 4) & 0xFF0; gte_ldRFC(t);
            t = (c >> 4) & 0xFF0; gte_ldGFC(t);
            t = (c >> 12) & 0xFF0; gte_ldBFC(t); }
            gte_lddp_n(k);
            gte_dpcs();
            a++;
            b++;
            gte_strgb(&s->cols[i]);
        }

        gte_ldRFC(D_800EC060_roomGrid.fogColour.r);
        gte_ldGFC(D_800EC060_roomGrid.fogColour.g);
        gte_ldBFC(D_800EC060_roomGrid.fogColour.b);
    } else {
        {
        u32 *cc = m->colors;

        for (i = 0; i < h->count; i++) {
            gte_ldirv(0x1000, 0, 0);
            gte_ldrgb(&cc[i]);
            gte_cc();
            gte_strgb_r(&s->cols[i]);
        }
        }
    }

    Model_EmitPrims_800180D8(ot, prims, verts);
}
