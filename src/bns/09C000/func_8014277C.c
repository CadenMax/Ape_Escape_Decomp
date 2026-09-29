#include "ctx.h"

typedef struct Item {
    /* 0x00 */ u8 unk0[0xE];
    /* 0x0E */ s16 unkE;
    /* 0x10 */ u8 unk10[0x8];
    /* 0x18 */ u16 unk18;
    /* 0x1A */ u8 unk1A[0x1E];
} Item;

typedef struct Slot {
    /* 0x00 */ u8 unk0[0x16];
    /* 0x16 */ s16 unk16;
    /* 0x18 */ u8 unk18[0x8];
} Slot;

typedef struct Arg {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
} Arg;

typedef struct Struct800EC410 {
    /* 0x0000 */ u8 unk0[0x8214];
    /* 0x8214 */ Item *unk8214;
} Struct800EC410;

extern Struct800EC410 D_800EC410;
extern Slot *D_800B4E24;
extern s32 Save_ProgressByte_8009648C(s32);

s32 func_8014277C(Arg *arg0) {
    Item *temp;

    if (Save_ProgressByte_8009648C(5) == 5) {
        temp = &D_800EC410.unk8214[arg0->unk4];
        temp->unk18 |= 0x8000;
        if (temp->unkE >= 0) {
            D_800B4E24[temp->unkE].unk16 = 0;
        }
    }
    return 0;
}
