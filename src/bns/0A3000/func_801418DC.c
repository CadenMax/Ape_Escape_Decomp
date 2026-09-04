#include "ctx.h"

typedef struct Entry801418DC {
    /* 0x00 */ u8 pad0[0x0E];
    /* 0x0E */ s16 unkE;
    /* 0x10 */ u8 pad10[0x08];
    /* 0x18 */ u16 unk18;
    /* 0x1A */ u8 pad1A[0x1E];
} Entry801418DC; /* size 0x38 */

typedef struct Slot801418DC {
    /* 0x00 */ u8 pad0[0x16];
    /* 0x16 */ u16 unk16;
    /* 0x18 */ u8 pad18[0x08];
} Slot801418DC; /* size 0x20 */

typedef struct Anim801418DC {
    /* 0x00 */ u8 pad0[0x06];
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ u16 unkC;
    /* 0x0E */ u16 unkE;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ u16 unk12;
    /* 0x14 */ s16 unk14;
} Anim801418DC;

typedef struct Big801418DC {
    /* 0x0000 */ u8 pad0[0x8214];
    /* 0x8214 */ Entry801418DC *unk8214;
} Big801418DC;

extern Big801418DC D_800EC410;
extern Slot801418DC *D_800B4E24;

s32 func_801418DC(Anim801418DC *arg0) {
    s16 sp[8];
    s32 num;
    s32 den;
    Entry801418DC *entry;

    arg0->unk6++;
    if (arg0->unk6 < arg0->unkA * 2) {
        if (arg0->unk6 >= (arg0->unk14 / 2) * 2) {
            sp[0] = arg0->unkC >> 8;
            sp[1] = (u8)arg0->unkC;
            sp[2] = arg0->unkE >> 8;
            sp[3] = (u8)arg0->unkE;
            sp[4] = arg0->unk10 >> 8;
            sp[5] = (u8)arg0->unk10;
            sp[6] = arg0->unk12 >> 8;
            sp[7] = (u8)arg0->unk12;
            num = arg0->unk6 - (arg0->unk14 / 2) * 2;
            den = arg0->unk14 * 2;
            if ((num % den) == 0) {
                entry = &D_800EC410.unk8214[sp[num / den]];
                entry->unk18 = (entry->unk18 & 0xFFF0) | 2;
                D_800B4E24[entry->unkE].unk16 = 0xFFFF;
            }
        }
    }
    return 0;
}
