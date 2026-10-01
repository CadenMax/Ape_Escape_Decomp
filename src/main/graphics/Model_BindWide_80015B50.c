#include "ctx.h"

typedef struct Hdr {
    s32 unk0;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    s32 data[1];
} Hdr;

typedef struct Out {
    Hdr *unk0;
    void *unk4;
    void *unk8;
    void *unkC;
    void *unk10;
    void *unk14;
} Out;

extern s32 D_800E9D20_boneMats;

void Model_BindWide_80015B50(Out *o, u8 *p) {
    Hdr *h = (Hdr *)p;
    o->unk0 = (Hdr *)p;
    o->unkC = p + (h->unk8 * 4 + 0xC);
    p += (o->unk0->unk8 + o->unk0->unk4 * 3) * 4 + 0xC;
    o->unk10 = p;
    o->unk8 = p + o->unk0->unk6 * 16;
    o->unk4 = o->unk0->data;
    o->unk14 = &D_800E9D20_boneMats;
}
