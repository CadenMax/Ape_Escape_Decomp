#include "ctx.h"
#include "roomgrid.h"

typedef struct UnkA17CF4Sub {
    s8 pad0[8];
    u16 colourCount;                    // colour count
} UnkA17CF4Sub;

typedef struct UnkA17CF4 {
    UnkA17CF4Sub *model;                // model header
    CVECTOR *colours;                   // CVECTOR colours lit into the scratchpad
    void *prims;                        // polygon list
} UnkA17CF4;

typedef struct Scratch17CF4 {
    CVECTOR cols[0xF0];
    u16 fogScale;                       // depth-cue scale: copied from D_800EC060_roomGrid.fogScale; the emitters compute ((otz - fogStart) * fogScale) >> 12
    u16 fogStart;                       // depth-cue start: copied from D_800EC060_roomGrid.fogStart; the emitters subtract it from otz (and fogStart * 4 from each SZ)
    u16 clutOffset;                     // added into each textured prim's clut (clutOffset << 16 onto the u0/v0/clut word) by the emitters
    u16 uvOffset;                       // added to each vertex's u/v halfword by Model_EmitGT4 (low byte u, high byte v; Radar_UpdateGadget scrolls v by the frame counter)
    s8 pad3C8[0x3F4 - 0x3C8];
    u8 emitFlags;                       // emitter flags byte: bit 1 tested by every Model_Emit* and Model_Subdiv*, bit 4 by the FT3/G3/GT3/FT4/G4/GT4 emitters, bit 2 by FT4/GT4, bit 8 by FT3
} Scratch17CF4;

extern void Model_EmitPrims_800180D8(void *, void *, void *, s32);

// Lights the model's vertex colours (GTE colour calc into the scratchpad) and
// emits its polygons into ordering table `ot` via Model_EmitPrims.
void Model_Draw_80017CF4(void *ot, void *verts, UnkA17CF4 *mdl) {
    Scratch17CF4 *s;
    CVECTOR *src;
    void *p;
    s32 i;
    s32 n;

    s = (Scratch17CF4 *)0x1F800000;
    n = mdl->model->colourCount;
    p = mdl->prims;
    src = mdl->colours;

    for (i = 0; i < n; i++) {
        gte_ldirv(0x1000, 0, 0);
        gte_ldrgb(&src[i]);
        gte_cc();
        gte_strgb(&s->cols[i]);
    }

    s->uvOffset = 0;
    s->clutOffset = 0;
    s->emitFlags = 2;
    s->fogScale = D_800EC060_roomGrid.fogScale;
    s->fogStart = D_800EC060_roomGrid.fogStart;
    Model_EmitPrims_800180D8(ot, p, verts, n);
}
