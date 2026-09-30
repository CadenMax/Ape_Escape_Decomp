#include "ctx.h"
#include "finalget.h"

typedef struct SparkSrc {
    /* 0x0 */ u16 x;
    /* 0x2 */ u16 y;
    /* 0x4 */ u16 z;
} SparkSrc;

extern u16 D_800AE9D0_rand1;
extern FinalGetChunk D_801423D8_chunks[];

#define RND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

void FinalGet_ChunksBurst_8013D364(SparkSrc *src) {
    s32 i;
    u16 x;
    u16 y;
    u16 z;

    x = src->x;
    y = src->y;
    z = src->z;
    for (i = 79; i >= 0; i--) {
        D_801423D8_chunks[i].life = ((RND() >> 8) & 0x1F) + 0x28;
        D_801423D8_chunks[i].x = x + (((RND() >> 8) - 0x80) * 2);
        D_801423D8_chunks[i].y = y - (((RND() >> 8) - 0x80) * 2);
        D_801423D8_chunks[i].z = z + (((RND() >> 8) - 0x80) * 2);
        D_801423D8_chunks[i].vx = ((s32) ((RND() >> 8) - 0x80)) / 2;
        D_801423D8_chunks[i].vy = -((RND() >> 8) & 0x3F) - 0x20;
        D_801423D8_chunks[i].vz = ((s32) ((RND() >> 8) - 0x80)) / 2;
    }
}
