#include "ctx.h"

typedef struct Drop {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ s16 z;
    /* 0x6 */ u8 unk6;
    /* 0x7 */ u8 unk7;
    /* 0x8 */ u8 unk8;
    /* 0x9 */ u8 unk9;
    /* 0xA */ s16 unkA;
} Drop;

typedef struct Src {
    u8 pad[0x24];
    s32 x;
    s32 y;
    s32 z;
} Src;

extern u16 D_800AE9D0_rand1;
extern Drop D_801427C0_chargeLines[];

#define RND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

void FinalGet_ChargeLinesSpawn_8013EEC0(Src *arg0, s32 arg1) {
    s32 i;
    s16 t;
    Drop *p;
    s32 life;
    s32 k;

    i = 31;
    p = D_801427C0_chargeLines;
    life = 0x20;

    for (; i >= 0; i--, p++) {
        p->unk6 = life;
        p->unk7 = (RND() >> 8) & 1;
        p->unk8 = (RND() >> 8) & 0xF;
        k = -0x24E;
        if (arg1 != 0) {
            p->x = arg0->x + (((RND() >> 8) - 0x80) << 4);
            t = ((RND() >> 4) & 0xFF0) - 0xA4E;
            p->y = arg0->y + t;
            p->z = arg0->z + (((RND() >> 8) - 0x80) << 4);
            p->unkA = k;
        } else {
            p->x = arg0->x + (((RND() >> 8) - 0x80) << 3);
            p->y = arg0->y - ((RND() >> 6) & 0x3FC);
            p->z = arg0->z + (((RND() >> 8) - 0x80) << 3);
            p->unkA = -0x40;
        }
    }
}
