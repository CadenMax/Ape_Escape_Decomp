#include "ctx.h"
#include "roomgrid.h"

typedef struct Model {
    u8 pad0[8];
    u16 colourCount;                    // colour count (Model_BindAuto Hdr.colourCount): CVECTOR words lit into the scratchpad
    u16 unkA;
    u32 colours[1];                     // CVECTOR colour words after the header (+0xC), lit by the GTE
} Model;

typedef struct Actor {
    Model *model;                       // 0x00 FinalGetBoss.model (model header)
    s32 unk4;
    s32 unk8;
} Actor;

typedef struct Scratch {
    u32 cols[240];                      // colours the prim emitters read (scratchpad 0x1F800000): the model colours through the GTE at full intensity, or at half (0x800) plus the tint when tint is nonzero
    s16 fogScale;                       // copy of D_800EC060_roomGrid.fogScale
    s16 fogStart;                       // copy of D_800EC060_roomGrid.fogStart
    s16 clutOffset;                     // clut offset (0 here)
    s16 uvOffset;                       // uv offset (0 here)
    u8 pad3C8[0x2C];
    u8 emitFlags;                       // Model_EmitPrims emit flags (6 here)
} Scratch;

extern void Model_EmitPrims_800180D8(s32 *, s32, s32 *);

void FinalGet_DrawModelTinted_8013D0A0(s32 *ot, s32 *out, Actor *actor, s32 tint) {
    Scratch *sp = (Scratch *)0x1F800000;
    s32 model = actor->unk8;
    s32 i;
    u32 *src;
    u32 *dst;

    if (tint == 0) {
        dst = sp->cols;
        src = actor->model->colours;

        for (i = 0; i < actor->model->colourCount; i++) {
            gte_ldirv(0x1000, 0, 0);
            gte_ldrgb(&src[i]);
            gte_cc();
            gte_strgb(&dst[i]);
        }
    } else {
        dst = sp->cols;
        src = actor->model->colours;

        for (i = 0; i < actor->model->colourCount; i++) {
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
    Model_EmitPrims_800180D8(ot, model, out);
}
