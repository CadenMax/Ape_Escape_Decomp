#include "ctx.h"
#include "room56boss.h"

typedef struct {
    u16 x;
    u16 y;
    u16 z;
} SrcPos;

extern u16 D_800AE9D0_rand1;
extern Room56BossShard D_80144C18_shards[80];

#define RND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

void SpecterLand_Room56Boss_SpawnShardBurst_8013D4A4(void *pos) {
    SrcPos *src = (SrcPos *)pos;
    s32 i;
    u16 x;
    u16 y;
    u16 z;

    x = src->x;
    y = src->y;
    z = src->z;

    for (i = 79; i >= 0; i--) {
        D_80144C18_shards[i].life = ((RND() >> 8) & 0x1F) + 0x28;
        D_80144C18_shards[i].x = x + (((RND() >> 8) - 0x80) * 2);
        D_80144C18_shards[i].y = y - (((RND() >> 8) - 0x80) * 2);
        D_80144C18_shards[i].z = z + (((RND() >> 8) - 0x80) * 2);
        D_80144C18_shards[i].vx = ((RND() >> 8) - 0x80) / 2;
        D_80144C18_shards[i].vy = -((RND() >> 8) & 0x3F) - 0x20;
        D_80144C18_shards[i].vz = ((RND() >> 8) - 0x80) / 2;
    }
}
