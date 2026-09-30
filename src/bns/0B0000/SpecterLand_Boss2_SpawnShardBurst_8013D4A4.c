#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s8  unk8;
    s8  unk9;
    s8  unkA;
    s8  unkB;
} Particle;

typedef struct {
    u16 x;
    u16 y;
    u16 z;
} SrcPos;

extern u16 D_800AE9D0_rand1;
extern Particle D_80144C18_shards[80];

#define RND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

void SpecterLand_Boss2_SpawnShardBurst_8013D4A4(void *arg0) {
    SrcPos *src = (SrcPos *)arg0;
    s32 i;
    u16 x;
    u16 y;
    u16 z;

    x = src->x;
    y = src->y;
    z = src->z;
    for (i = 79; i >= 0; i--) {
        D_80144C18_shards[i].unkA = ((RND() >> 8) & 0x1F) + 0x28;
        D_80144C18_shards[i].unk0 = x + (((RND() >> 8) - 0x80) * 2);
        D_80144C18_shards[i].unk2 = y - (((RND() >> 8) - 0x80) * 2);
        D_80144C18_shards[i].unk4 = z + (((RND() >> 8) - 0x80) * 2);
        D_80144C18_shards[i].unk8 = ((RND() >> 8) - 0x80) / 2;
        D_80144C18_shards[i].unk6 = -((RND() >> 8) & 0x3F) - 0x20;
        D_80144C18_shards[i].unk9 = ((RND() >> 8) - 0x80) / 2;
    }
}
