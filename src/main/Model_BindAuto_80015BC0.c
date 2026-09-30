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
    u8 *unk10;
    void *unk14;
} Out;

extern s32 D_800E9D20_boneMats;

void Model_BindAuto_80015BC0(Out *o, u8 *p) {
    Hdr *h = (Hdr *)p;
    o->unk0 = (Hdr *)p;
    o->unkC = p + (h->unk8 * 4 + 0xC);
    p += (o->unk0->unk8 + o->unk0->unk4 * 3) * 4 + 0xC;
    o->unk10 = p;
    o->unk4 = o->unk0->data;
    {
        u8 *b;
        s32 s;
        if (o->unk0->unkA != 0) {
            b = o->unk10;
            s = o->unk0->unk6 * 16;
        } else {
            b = o->unk10;
            s = o->unk0->unk6 * 8;
        }
        b += s;
        do {
            o->unk8 = b;
        } while (0);
    }
    o->unk14 = &D_800E9D20_boneMats;
}
