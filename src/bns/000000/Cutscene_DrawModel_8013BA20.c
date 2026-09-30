#include "ctx.h"

typedef struct UnkBA20Sub {
    s8 pad0[8];
    u16 unk8;
} UnkBA20Sub;

typedef struct UnkBA20 {
    UnkBA20Sub *unk0;
    CVECTOR *unk4;
    void *unk8;
} UnkBA20;

typedef struct UnkBA20Arg3 {
    u16 unk0;
    u16 unk2;
    u8 unk4;
} UnkBA20Arg3;

typedef struct ScratchBA20 {
    CVECTOR cols[0xF0];
    u16 unk3C0;
    u16 unk3C2;
    u16 unk3C4;
    u16 unk3C6;
    s8 pad3C8[0x3F4 - 0x3C8];
    u8 unk3F4;
} ScratchBA20;

typedef struct UnkEC060 {
    s8 pad0[0x24];
    u16 unk24;
    s8 pad26[2];
    u16 unk28;
} UnkEC060;

extern UnkEC060 D_800EC060_roomGrid;
extern void Model_EmitPrims_800180D8(void *, void *, void *);

void Cutscene_DrawModel_8013BA20(void *ot, void *verts, UnkBA20 *obj, UnkBA20Arg3 *params) {
    ScratchBA20 *s;
    CVECTOR *src;
    void *p;
    s32 i;
    UnkBA20 *a;

    a = obj;
    s = (ScratchBA20 *)0x1F800000;
    p = a->unk8;
    src = a->unk4;
    for (i = 0; i < a->unk0->unk8; i++) {
        gte_ldirv(0x1000, 0, 0);
        gte_ldrgb(&src[i]);
        gte_cc();
        gte_strgb(&s->cols[i]);
    }
    s->unk3C0 = D_800EC060_roomGrid.unk24;
    s->unk3C2 = D_800EC060_roomGrid.unk28;
    s->unk3C6 = params->unk0;
    s->unk3C4 = params->unk2;
    s->unk3F4 = params->unk4;
    Model_EmitPrims_800180D8(ot, p, verts);
}
