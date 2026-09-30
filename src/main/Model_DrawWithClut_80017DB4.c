#include "ctx.h"

typedef struct UnkA17DB4Sub {
    s8 pad0[8];
    u16 unk8;
} UnkA17DB4Sub;

typedef struct UnkA17DB4 {
    UnkA17DB4Sub *unk0;
    CVECTOR *unk4;
    void *unk8;
} UnkA17DB4;

typedef struct Scratch17DB4 {
    CVECTOR cols[0xF0];
    u16 unk3C0;
    u16 unk3C2;
    u16 unk3C4;
    u16 unk3C6;
    s8 pad3C8[0x3F4 - 0x3C8];
    u8 unk3F4;
} Scratch17DB4;

typedef struct UnkEC060 {
    s8 pad0[0x24];
    u16 unk24;
    s8 pad26[2];
    u16 unk28;
} UnkEC060;

extern UnkEC060 D_800EC060;
extern void Model_EmitPrims_800180D8(void *, void *, void *, s32);

// // Model_Draw_80017CF4 with emit flags 6 (scratch +0x3F4) and clut offset arg3 (scratch +0x3C4, added into each textured prim's clut word). Callers: Monkey_Draw (lampTex + variant), Capture_Draw, Title_DrawScene, func_80071A58.
void Model_DrawWithClut_80017DB4(void *arg0, void *arg1, UnkA17DB4 *arg2, s32 arg3) {
    Scratch17DB4 *s;
    CVECTOR *src;
    void *p;
    s32 i;
    s32 n;

    s = (Scratch17DB4 *)0x1F800000;
    p = arg2->unk8;
    s->unk3C6 = 0;
    s->unk3C4 = arg3;
    s->unk3F4 = 6;
    s->unk3C0 = D_800EC060.unk24;
    s->unk3C2 = D_800EC060.unk28;
    n = arg2->unk0->unk8;
    src = arg2->unk4;
    for (i = 0; i < n; i++) {
        gte_ldirv(0x1000, 0, 0);
        gte_ldrgb(&src[i]);
        gte_cc();
        gte_strgb(&s->cols[i]);
    }
    Model_EmitPrims_800180D8(arg0, p, arg1, n);
}
