#include "ctx.h"
#include "roomgrid.h"

typedef struct Unk0 {
    char pad0[8];
    u16 colourCount;                    // colour count
} Unk0;

typedef struct Scratch {
    u32 cols[240];                      // scratchpad colour table
    u16 fogScale;                       // depth-cue scale: copied from D_800EC060_roomGrid.fogScale; the emitters compute ((otz - fogStart) * fogScale) >> 12
    u16 fogStart;                       // depth-cue start: copied from D_800EC060_roomGrid.fogStart; the emitters subtract it from otz (and fogStart * 4 from each SZ)
    u16 clutOffset;                     // added into each textured prim's clut (clutOffset << 16 onto the u0/v0/clut word) by the emitters
    u16 uvOffset;                       // added to each vertex's u/v halfword by Model_EmitGT4 (low byte u, high byte v; Radar_UpdateGadget scrolls v by the frame counter)
    char pad3C8[0x2C];
    u8 emitFlags;                       // emitter flags byte; Model_EmitFT4 / Model_EmitGT4 test bits 1 / 2 / 4
} Scratch;

// Fills the scratchpad colour table with one colour (colour) for the model's colour count and sets +0x3C6 = arg1, clut offset +0x3C4 = clut, emit flags +0x3F4 = flags and the fog pair. Only caller Radar_UpdateGadget_80099E50 (flags 6).
void Model_SetFlatColour_80020A40(Unk0 **mdl, u16 uvOffset, u16 clut, u8 flags, u32 colour) {
    Scratch *s = (Scratch *)0x1F800000;
    s32 i;

    for (i = 0; i < (*mdl)->colourCount; i++) {
        s->cols[i] = colour;
    }
    s->uvOffset = uvOffset;
    s->clutOffset = clut;
    s->emitFlags = flags;
    s->fogScale = D_800EC060_roomGrid.fogScale;
    s->fogStart = D_800EC060_roomGrid.fogStart;
}
