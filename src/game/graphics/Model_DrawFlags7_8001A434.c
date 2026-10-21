#include "ctx.h"

typedef struct {
    u8 pad[0xE];
    u16 count;
} ModelHdr;

typedef struct {
    CVECTOR cols[0xF0];
    u16 unk3C0;
    u16 unk3C2;
    u16 unk3C4;
    u16 unk3C6;
    s8 pad3C8[0x3F4 - 0x3C8];
    u8 emitFlags;                       // emitter flags byte: bit 1 tested by every Model_Emit* and Model_Subdiv*, bit 4 by the FT3/G3/GT3/FT4/G4/GT4 emitters, bit 2 by FT4/GT4, bit 8 by FT3
} Scratch;

typedef struct {
    ModelHdr *hdr;
    CVECTOR *colors;
    u8 *prims;
} Model;

extern u8 *Model_EmitF3_80018EC0(void *, u8 *, void *);
extern u8 *Model_EmitFT3_8001980C(void *, u8 *, void *);
extern u8 *Model_EmitF4_800191F8(void *, u8 *, void *);
extern u8 *Model_EmitFT4_8001A5B8(void *, u8 *, void *);
extern u8 *Model_EmitG3_80018270(void *, u8 *, void *);
extern u8 *Model_EmitGT3_80019DFC(void *, u8 *, void *);
extern u8 *Model_EmitG4_80018624(void *, u8 *, void *);
extern u8 *Model_EmitGT4_8001B3EC(void *, u8 *, void *);

// Model draw with emit mode 7: lights the colours, then the Model_EmitPrims prim-code dispatch inlined as a loop. Callers: RoomModels_Draw_80016F54 (room drawing) and three BNS segments.
void Model_DrawFlags7_8001A434(void *ot, void *verts, Model *model) {
    u8 *p;
    Scratch *s;
    CVECTOR *src;
    s32 i;
    s32 n;

    s = (Scratch *)0x1F800000;
    p = model->prims;
    ((Scratch *)0x1F800000)->emitFlags = 7;
    n = model->hdr->count;
    src = model->colors;

    for (i = 0; i < n; i++) {
        gte_ldirv(0x1000, 0, 0);
        gte_ldrgb(&src[i]);
        gte_cc();
        gte_strgb(&s->cols[i]);
    }
    while (1) {
        switch (p[3] & 0xFC) {
        case 0x20:
            p = Model_EmitF3_80018EC0(ot, p, verts);
            break;
        case 0x24:
            p = Model_EmitFT3_8001980C(ot, p, verts);
            break;
        case 0x28:
            p = Model_EmitF4_800191F8(ot, p, verts);
            break;
        case 0x2C:
            p = Model_EmitFT4_8001A5B8(ot, p, verts);
            break;
        case 0x30:
            p = Model_EmitG3_80018270(ot, p, verts);
            break;
        case 0x34:
            p = Model_EmitGT3_80019DFC(ot, p, verts);
            break;
        case 0x38:
            p = Model_EmitG4_80018624(ot, p, verts);
            break;
        case 0x3C:
            p = Model_EmitGT4_8001B3EC(ot, p, verts);
            break;
        default:
            return;
        }
    }
}
