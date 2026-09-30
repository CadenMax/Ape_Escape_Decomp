#include "ctx.h"

typedef struct UnkFC48 {
    u8 unk0[0xA];
    s8 unkA;
    s8 unkB;
    u8 unkC[0x26];
    s16 unk32;
    s16 unk34;
    s16 unk36;
} UnkFC48;

extern UnkFC48 D_8013FC48[2];

void GalaxyMonkey_UpdateVibration_8013E908(void) {
    s32 i;
    UnkFC48 *p;

    for (i = 0; i < 2; i++) {
        p = &D_8013FC48[i];
        if (p->unk32 != 0) {
            if (p->unk34 > 0) {
                p->unk34--;
            } else {
                p->unkA = 0;
            }
            if (p->unk36 > 0) {
                p->unk36--;
            } else {
                p->unkB = 0;
            }
        } else {
            p->unkA = 0;
            p->unkB = 0;
        }
    }
}
