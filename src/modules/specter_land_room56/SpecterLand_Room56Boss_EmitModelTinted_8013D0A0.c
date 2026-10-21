#include "ctx.h"
#include "roomgrid.h"

typedef struct Model {
    u8 pad0[8];
    u16 colourCount;                    // colour count (Model_BindAuto Hdr.colourCount)
    u16 unkA;
    u32 colours[1];                     // CVECTOR colour words after the header (+0xC), lit by the GTE
} Model;

typedef struct Actor {
    Model *model;                       // model header (object header +0x00)
    s32 unk4;
    s32 prims;                          // polygon list passed to Model_EmitPrims
} Actor;

typedef struct Scratch {
    u32 cols[240];                      // colours the prim emitters read (scratchpad 0x1F800000): GTE-lit model colours, plus the tint when nonzero
    s16 fogScale;                       // scratchpad draw block +0x3C0
    s16 fogStart;                       // scratchpad draw block +0x3C2
    s16 clutOffset;                     // scratchpad draw block +0x3C4 (0 here)
    s16 uvOffset;                       // scratchpad draw block +0x3C6 (0 here)
    u8 pad3C8[0x2C];
    u8 emitFlags;                       // scratchpad draw block +0x3F4 (6 here, as Model_DrawWithClut)
} Scratch;

extern void Model_EmitPrims_800180D8(s32 *, s32, s32 *);

void SpecterLand_Room56Boss_EmitModelTinted_8013D0A0(s32 *ot, s32 *verts, Actor *self, s32 tint) {
    Scratch *sp = (Scratch *)0x1F800000;
    s32 temp = self->prims;
    s32 i;
    u32 *src;
    u32 *dst;

    if (tint == 0) {
        dst = sp->cols;
        src = self->model->colours;

        for (i = 0; i < self->model->colourCount; i++) {
            gte_ldirv(0x1000, 0, 0);
            gte_ldrgb(&src[i]);
            gte_cc();
            gte_strgb(&dst[i]);
        }
    } else {
        dst = sp->cols;
        src = self->model->colours;

        for (i = 0; i < self->model->colourCount; i++) {
            gte_ldirv(0x800, 0, 0);
            gte_ldrgb(&src[i]);
            gte_cc();
            gte_strgb(&dst[i]);
            dst[i] += tint;
        }
    }

    sp->uvOffset = 0;
    sp->clutOffset = 0;
    sp->emitFlags = 6;
    sp->fogScale = D_800EC060_roomGrid.fogScale;
    sp->fogStart = D_800EC060_roomGrid.fogStart;
    Model_EmitPrims_800180D8(ot, temp, verts);
}
