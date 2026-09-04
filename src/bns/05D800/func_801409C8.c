#include "ctx.h"

typedef struct Entry {
    char pad0[0xE];
    s16 unkE;
    char pad10[8];
    u16 unk18;
    char pad1A[0x1E];
} Entry;

typedef struct Elem {
    char pad0[0x16];
    u16 unk16;
    char pad18[8];
} Elem;

typedef struct Thing {
    char pad0[6];
    u16 unk6;
    char pad8[2];
    s16 unkA;
    u16 unkC;
    u16 unkE;
    u16 unk10;
    u16 unk12;
    u16 unk14;
} Thing;

typedef struct Big {
    char pad0[0x8214];
    Entry *unk8214;
} Big;

extern Big D_800EC410;
extern Elem *D_800B4E24;

s32 func_801409C8(Thing *arg0) {
    s16 sp[8];
    s32 num;
    s32 den;
    Entry *e;

    arg0->unk6 = arg0->unk6 + 1;
    if ((s16)arg0->unk6 < (s16)arg0->unkA * 2) {
        if ((s16)arg0->unk6 >= ((s16)arg0->unk14 / 2) * 2) {
            sp[0] = arg0->unkC >> 8;
            sp[1] = (u8)arg0->unkC;
            sp[2] = arg0->unkE >> 8;
            sp[3] = (u8)arg0->unkE;
            sp[4] = arg0->unk10 >> 8;
            sp[5] = (u8)arg0->unk10;
            sp[6] = arg0->unk12 >> 8;
            sp[7] = (u8)arg0->unk12;
            num = (s16)arg0->unk6 - ((s16)arg0->unk14 / 2) * 2;
            den = (s16)arg0->unk14 * 2;
            if ((num % den) == 0) {
                e = &D_800EC410.unk8214[sp[num / den]];
                e->unk18 = (e->unk18 & 0xFFF0) | 2;
                D_800B4E24[e->unkE].unk16 = 0xFFFF;
            }
        }
    }
    return 0;
}
