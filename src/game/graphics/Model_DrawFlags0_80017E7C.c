#include "ctx.h"

typedef struct {
    u8 pad[0xE];
    u16 count;
} ModelHdr;

typedef struct {
    ModelHdr *hdr;
    u32 *colors;
    s32 prims;                          // polygon list
} Model;

typedef struct {
    u8 pad0[0x3C4];
    u16 clutOffset;                     // added into each textured prim's clut (clutOffset << 16 onto the u0/v0/clut word) by the emitters
    u16 uvOffset;                       // added to each vertex's u/v halfword by Model_EmitGT4 (low byte u, high byte v; Radar_UpdateGadget scrolls v by the frame counter)
    u8 pad1[0x2C];
    u8 emitFlags;                       // emitter flags byte: bit 1 tested by every Model_Emit* and Model_Subdiv*, bit 4 by the FT3/G3/GT3/FT4/G4/GT4 emitters, bit 2 by FT4/GT4, bit 8 by FT3
} Scratch;

extern void Model_EmitPrims_800180D8(void *arg0, s32 arg1, MATRIX *arg2);

// Like RoomModel_Draw's non-animated path: lights header +0xE vertex colours into the scratchpad with emit mode 0, then Model_EmitPrims. Callers: Effect_UpdateDebris, bns.0B0000.
void Model_DrawFlags0_80017E7C(void *ot, MATRIX *verts, Model *model) {
    Scratch *scr;
    u32 *src;
    u32 *dst;
    s32 i;
    s32 n;
    s32 prims;

    prims = model->prims;
    scr = (Scratch *)0x1F800000;
    scr->emitFlags = 0;
    scr->uvOffset = 0;
    scr->clutOffset = 0;

    n = model->hdr->count;
    src = model->colors;
    dst = (u32 *)0x1F800000;

    for (i = 0; i < n; i++) {
        gte_ldirv(0x1000, 0, 0);
        gte_ldrgb(&src[i]);
        gte_cc();
        gte_strgb(&dst[i]);
    }

    Model_EmitPrims_800180D8(ot, prims, verts);
}
