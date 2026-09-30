#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s8 unk8;
    s8 unk9;
    s8 unkA;
    s8 unkB;
} Particle;

typedef struct {
    u16 x;
    u16 y;
    u16 z;
} Pos;

extern u16 D_800AE9D0_rand1;
extern Particle D_80142368_debris[];

#define RND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

void SpecterLand_BossDebrisBurst_8013D8E4(Pos *arg0) {
    s32 i;
    Particle *p;
    u16 x;
    u16 y;
    u16 z;

    x = arg0->x;
    y = arg0->y;
    z = arg0->z;
    for (i = 0x4F; i >= 0; i--) {
        p = &D_80142368_debris[i];
        p->unkA = ((RND() >> 8) & 0x1F) + 0x28;
        p->unk0 = x + (((RND() >> 8) - 0x80) * 2);
        p->unk2 = y - (((RND() >> 8) - 0x80) * 2);
        p->unk4 = z + (((RND() >> 8) - 0x80) * 2);
        p->unk8 = ((s32)((RND() >> 8) - 0x80)) / 2;
        p->unk6 = -((RND() >> 8) & 0x3F) - 0x20;
        p->unk9 = ((s32)((RND() >> 8) - 0x80)) / 2;
    }
}
