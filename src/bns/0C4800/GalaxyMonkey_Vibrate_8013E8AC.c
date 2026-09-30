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

void GalaxyMonkey_Vibrate_8013E8AC(s32 arg0, s32 arg1, u8 arg2, s16 arg3) {
    Entry *entry = &D_8013FC48[arg0];

    if (entry->unk32 != 0) {
        switch (arg1) {
        case 0:
            entry->unkA = arg2;
            entry->unk34 = arg3;
            break;
        case 1:
            entry->unkB = arg2;
            entry->unk36 = arg3;
            break;
        }
    }
}
