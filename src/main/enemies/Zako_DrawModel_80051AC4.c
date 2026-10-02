#include "ctx.h"
#include "roomgrid.h"

typedef struct Model {
    u8 pad0[8];
    u16 colourCount;                    // colours lit by the GTE loop
    u16 unkA;
    u32 colours[1];                     // the model's colours (header + 0xC)
} Model;

typedef struct Actor {
    Model *model;                       // model header
    s32 unk4;
    s32 prims;                          // polygon packets for Model_EmitPrims_800180D8
} Actor;

typedef struct Scratch {
    u32 colours[240];                   // lit colours (scratchpad 0x1F800000)
    s16 fogScale;                       // depth-cue scale (from D_800EC060_roomGrid.fogScale)
    s16 fogStart;                       // depth-cue start (from D_800EC060_roomGrid.fogStart)
    s16 clutOffset;                     // added to each textured prim's clut (0 here)
    s16 unk3C6;
    u8 pad3C8[0x2C];
    u8 emitFlags;                       // model emitters' flags byte (2 for boned models)
} Scratch;

extern void Model_EmitPrims_800180D8(s32 *, s32, s32 *);

void Zako_DrawModel_80051AC4(s32 *ot, s32 *verts, Actor *obj, s32 tint) {
    Scratch *sp = (Scratch *)0x1F800000;
    s32 temp = obj->prims;
    s32 i;
    u32 *src;
    u32 *dst;

    if (tint == 0) {
        dst = sp->colours;
        src = obj->model->colours;
        for (i = 0; i < obj->model->colourCount; i++) {
            gte_ldirv(0x1000, 0, 0);
            gte_ldrgb(&src[i]);
            gte_cc();
            gte_strgb(&dst[i]);
        }
    } else {
        dst = sp->colours;
        src = obj->model->colours;
        for (i = 0; i < obj->model->colourCount; i++) {
            gte_ldirv(0x1000, 0, 0);
            gte_ldrgb(&src[i]);
            gte_cc();
            gte_strgb(&dst[i]);
            dst[i] |= tint;
        }
    }
    sp->unk3C6 = 0;
    sp->clutOffset = 0;
    sp->emitFlags = 2;
    sp->fogScale = D_800EC060_roomGrid.fogScale;
    sp->fogStart = D_800EC060_roomGrid.fogStart;
    Model_EmitPrims_800180D8(ot, temp, verts);
}
