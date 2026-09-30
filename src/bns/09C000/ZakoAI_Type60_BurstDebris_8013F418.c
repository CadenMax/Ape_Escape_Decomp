#include "ctx.h"
#include "zako.h"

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

extern u16 D_800AE9D0_rand1;
extern Particle D_80142C40_type60Debris[];

#define RND() ((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8)

void ZakoAI_Type60_BurstDebris_8013F418(Zako *s) {
    Particle *p;
    s32 i;

    for (i = 0; i < 16; i++) {
        p = &D_80142C40_type60Debris[i];
        p->unk24 = s->posX;
        p->unk28 = s->posY;
        p->unk2C = s->posZ;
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
        p->unk82 = s->slot;
        p->unk86 = s->posY - 50;
        p->unk84 = 4096 / (i % 4 + 1);
    }
}
