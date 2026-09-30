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
    u8 unk3F4;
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
extern u8 *func_8001B3EC(void *, u8 *, void *);

// // Model draw with emit mode 7: lights the colours, then the Model_EmitPrims prim-code dispatch inlined as a loop. Callers: func_80016F54 (room drawing) and three BNS segments.
void func_8001A434(void *arg0, void *arg1, Model *model) {
    u8 *p;
    Scratch *s;
    CVECTOR *src;
    s32 i;
    s32 n;

    s = (Scratch *)0x1F800000;
    p = model->prims;
    ((Scratch *)0x1F800000)->unk3F4 = 7;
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
            p = Model_EmitF3_80018EC0(arg0, p, arg1);
            break;
        case 0x24:
            p = Model_EmitFT3_8001980C(arg0, p, arg1);
            break;
        case 0x28:
            p = Model_EmitF4_800191F8(arg0, p, arg1);
            break;
        case 0x2C:
            p = Model_EmitFT4_8001A5B8(arg0, p, arg1);
            break;
        case 0x30:
            p = Model_EmitG3_80018270(arg0, p, arg1);
            break;
        case 0x34:
            p = Model_EmitGT3_80019DFC(arg0, p, arg1);
            break;
        case 0x38:
            p = Model_EmitG4_80018624(arg0, p, arg1);
            break;
        case 0x3C:
            p = func_8001B3EC(arg0, p, arg1);
            break;
        default:
            return;
        }
    }
}
