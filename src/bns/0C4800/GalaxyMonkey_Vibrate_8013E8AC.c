#include "ctx.h"

typedef struct {
    u8 pad0[0xA];
    u8 unkA;
    u8 unkB;
    u8 padC[0x26];
    s16 unk32;
    s16 unk34;
    s16 unk36;
} Entry;

extern Entry D_8013FC48[];

void GalaxyMonkey_Vibrate_8013E8AC(s32 player, s32 motor, u8 power, s16 time) {
    Entry *entry = &D_8013FC48[player];

    if (entry->unk32 != 0) {
        switch (motor) {
        case 0:
            entry->unkA = power;
            entry->unk34 = time;
            break;
        case 1:
            entry->unkB = power;
            entry->unk36 = time;
            break;
        }
    }
}
