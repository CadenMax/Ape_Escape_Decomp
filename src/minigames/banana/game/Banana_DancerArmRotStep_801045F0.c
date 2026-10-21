#include "ctx.h"

typedef struct Unk801045F0Entry {
    s16 ang0;                           // target angle (Swing.ang0)
    u16 ang;                            // current angle (Swing.ang)
    s16 unk4; // 0x4
    s8 count;                           // frames for the turn (Swing.count / ArmStart dur)
    s8 unk7; // 0x7
    s8 unk8[6]; // 0x8
} Unk801045F0Entry;

typedef struct Unk801045F0 {
    u8 unk0[0x216]; // 0x000
    Unk801045F0Entry entries[1]; // 0x216
} Unk801045F0;

s32 Banana_DancerArmRotStep_801045F0(Unk801045F0 *self, s32 arm, s16 step) {
    s16 cur;
    s16 count;

    count = 0;
    cur = self->entries[arm].ang;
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
    } while (cur != self->entries[arm].ang0);

    return count / self->entries[arm].count;
}
