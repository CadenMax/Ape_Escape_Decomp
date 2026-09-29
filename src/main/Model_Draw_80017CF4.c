#include "ctx.h"

typedef struct UnkA17CF4Sub {
    s8 pad0[8];
    u16 unk8;
} UnkA17CF4Sub;

typedef struct UnkA17CF4 {
    UnkA17CF4Sub *unk0;
    CVECTOR *unk4;
    void *unk8;
} UnkA17CF4;

typedef struct Scratch17CF4 {
    CVECTOR cols[0xF0];
    u16 unk3C0;
    u16 unk3C2;
    u16 unk3C4;
    u16 unk3C6;
    s8 pad3C8[0x3F4 - 0x3C8];
    u8 unk3F4;
} Scratch17CF4;

typedef struct UnkEC060 {
    s8 pad0[0x24];
    u16 unk24;
    s8 pad26[2];
    u16 unk28;
} UnkEC060;

extern UnkEC060 D_800EC060;
extern void Model_EmitPrims_800180D8(void *, void *, void *, s32);

// Lights the model's vertex colours (GTE colour calc into the scratchpad) and
// emits its polygons into ordering table `arg0` via Model_EmitPrims.
void Model_Draw_80017CF4(void *arg0, void *arg1, UnkA17CF4 *arg2) {
    Scratch17CF4 *s;
    CVECTOR *src;
    void *p;
    s32 i;
    s32 n;

    s = (Scratch17CF4 *)0x1F800000;
    n = arg2->unk0->unk8;
    p = arg2->unk8;
    src = arg2->unk4;
    for (i = 0; i < n; i++) {
        gte_ldirv(0x1000, 0, 0);
        gte_ldrgb(&src[i]);
        gte_cc();
        gte_strgb(&s->cols[i]);
    }
    s->unk3C6 = 0;
    s->unk3C4 = 0;
    s->unk3F4 = 2;
    s->unk3C0 = D_800EC060.unk24;
    s->unk3C2 = D_800EC060.unk28;
    Model_EmitPrims_800180D8(arg0, p, arg1, n);
}
