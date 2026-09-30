#include "ctx.h"

typedef struct Spark {
    s16 x;
    s16 y;
    s16 z;
    s16 unk6;
    s8  unk8;
    s8  unk9;
    s8  unkA;
    s8  unkB;
} Spark;

typedef struct SparkSrc {
    u16 x;
    u16 y;
    u16 z;
} SparkSrc;

extern u16 D_800AE9D0_rand1;
extern Spark D_80143F08_debris[];

#define RND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

void TVTower_SpawnDebris_8013D554(SparkSrc *src) {
    s32 i;
    u16 x;
    u16 y;
    u16 z;

    x = src->x;
    y = src->y;
    z = src->z;

    for (i = 79; i >= 0; i--) {
        D_80143F08_debris[i].unkA = ((RND() >> 8) & 0x1F) + 0x28;
        D_80143F08_debris[i].x = x + (((RND() >> 8) - 0x80) * 2);
        D_80143F08_debris[i].y = y - (((RND() >> 8) - 0x80) * 2);
        D_80143F08_debris[i].z = z + (((RND() >> 8) - 0x80) * 2);
        D_80143F08_debris[i].unk8 = ((s32) ((RND() >> 8) - 0x80)) / 2;
        D_80143F08_debris[i].unk6 = -((RND() >> 8) & 0x3F) - 0x20;
        D_80143F08_debris[i].unk9 = ((s32) ((RND() >> 8) - 0x80)) / 2;
    }
}
