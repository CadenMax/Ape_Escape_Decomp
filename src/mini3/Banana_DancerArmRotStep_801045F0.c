#include "ctx.h"

typedef struct Unk801045F0Entry {
    /* 0x0 */ s16 unk0;
    /* 0x2 */ u16 unk2;
    /* 0x4 */ s16 unk4;
    /* 0x6 */ s8 unk6;
    /* 0x7 */ s8 unk7;
    /* 0x8 */ s8 unk8[6];
} Unk801045F0Entry;

typedef struct Unk801045F0 {
    /* 0x000 */ u8 unk0[0x216];
    /* 0x216 */ Unk801045F0Entry entries[1];
} Unk801045F0;

s32 Banana_DancerArmRotStep_801045F0(Unk801045F0 *self, s32 arm, s16 step) {
    s16 cur;
    s16 count;

    count = 0;
    cur = self->entries[arm].unk2;
    do {
        count += step;
        cur += step;
        if (step >= 0) {
            if (cur >= 0x800) {
                cur = -0x800;
            }
        } else {
            if (cur < -0x800) {
                cur = 0x600;
            }
        }
    } while (cur != self->entries[arm].unk0);
    return count / self->entries[arm].unk6;
}
