#include "ctx.h"

typedef struct Src {
    char pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char pad30[0xCB - 0x30];
    u8 unkCB;
} Src;

typedef struct Particle {
    char pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char pad30[0x70 - 0x30];
    s16 unk70;
    s16 unk72;
    s16 unk74;
    s16 unk76;
    s16 unk78;
    s16 unk7A;
    s16 unk7C;
    s16 unk7E;
    s16 unk80;
    u8 unk82;
    u8 unk83;
    s16 unk84;
    s16 unk86;
} Particle;

extern u16 D_800AE9D0;
extern Particle D_80142C40[];

#define RND() ((u16)(D_800AE9D0 = D_800AE9D0 * 5 + 1) >> 8)

void func_8013F418(Src *s) {
    Particle *p;
    s32 i;

    for (i = 0; i < 16; i++) {
        p = &D_80142C40[i];
        p->unk24 = s->unk24;
        p->unk28 = s->unk28;
        p->unk2C = s->unk2C;
        p->unk70 = (RND() - 128) / 8;
        p->unk74 = (RND() - 128) / 8;
        p->unk72 = -RND() / 5 - 32;
        p->unk76 = ((RND() & 0xF) * 4096) / 360;
        p->unk78 = ((RND() & 0xF) * 4096) / 360;
        p->unk7A = ((RND() & 0xF) * 4096) / 360;
        p->unk80 = 0;
        p->unk7E = 0;
        p->unk7C = 0;
        p->unk83 = 30;
        p->unk82 = s->unkCB;
        p->unk86 = s->unk28 - 50;
        p->unk84 = 4096 / (i % 4 + 1);
    }
}
