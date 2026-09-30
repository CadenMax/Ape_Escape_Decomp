#include "ctx.h"

typedef struct Spark {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ s16 z;
    /* 0x6 */ s16 unk6;
    /* 0x8 */ s8 unk8;
    /* 0x9 */ s8 unk9;
    /* 0xA */ s8 unkA;
    /* 0xB */ s8 unkB;
} Spark;

typedef struct SparkSrc {
    /* 0x0 */ u16 x;
    /* 0x2 */ u16 y;
    /* 0x4 */ u16 z;
} SparkSrc;

extern u16 D_800AE9D0_rand1;
extern Spark D_801423D8_chunks[];

#define RND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

void FinalGet_ChunksBurst_8013D364(SparkSrc *arg0) {
    s32 i;
    u16 x;
    u16 y;
    u16 z;

    x = arg0->x;
    y = arg0->y;
    z = arg0->z;
    for (i = 79; i >= 0; i--) {
        D_801423D8_chunks[i].unkA = ((RND() >> 8) & 0x1F) + 0x28;
        D_801423D8_chunks[i].x = x + (((RND() >> 8) - 0x80) * 2);
        D_801423D8_chunks[i].y = y - (((RND() >> 8) - 0x80) * 2);
        D_801423D8_chunks[i].z = z + (((RND() >> 8) - 0x80) * 2);
        D_801423D8_chunks[i].unk8 = ((s32) ((RND() >> 8) - 0x80)) / 2;
        D_801423D8_chunks[i].unk6 = -((RND() >> 8) & 0x3F) - 0x20;
        D_801423D8_chunks[i].unk9 = ((s32) ((RND() >> 8) - 0x80)) / 2;
    }
}
