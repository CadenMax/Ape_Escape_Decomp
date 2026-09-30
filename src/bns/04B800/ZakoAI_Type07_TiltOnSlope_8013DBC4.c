#include "ctx.h"

typedef union HalfWord {
    u32 w;
    u16 h;
} HalfWord;

typedef struct Actor {
    s8 unk00[0x28];
    HalfWord unk28;
    s8 unk2C[0x8E - 0x2C];
    u8 unk8E;
    s8 unk8F[0xBE - 0x8F];
    s16 unkBE;
    s8 unkC0[0xD4 - 0xC0];
    s16 unkD4;
} Actor;

void ZakoAI_Type07_TiltOnSlope_8013DBC4(Actor *a) {
    int diff;

    diff = a->unk28.w - a->unkBE;
    if ((u32) (a->unk8E - 5) < 2U) {
        diff = 0;
    }
    if (diff == 0) {
        s16 ang;
        u16 uang;

        ang = a->unkD4;
        uang = *(volatile u16 *) &a->unkD4;
        if (ang > 0) {
            a->unkD4 = uang - 10;
        } else if (ang < 0) {
            a->unkD4 = uang + 10;
        }
    } else {
        s16 ang2;
        u16 uang2;
        int v;

        ang2 = a->unkD4;
        uang2 = *(volatile u16 *) &a->unkD4;
        v = ang2;
        if (v < 0) {
            v = -v;
        }
        if (v < 0x71) {
            if (diff > 0) {
                a->unkD4 = uang2 + 10;
            } else {
                a->unkD4 = uang2 - 10;
            }
        }
    }
    a->unkBE = a->unk28.h;
}
