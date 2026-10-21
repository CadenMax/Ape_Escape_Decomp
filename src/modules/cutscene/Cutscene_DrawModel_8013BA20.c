#include "ctx.h"
#include "roomgrid.h"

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

extern void Model_EmitPrims_800180D8(void *, void *, void *);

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
