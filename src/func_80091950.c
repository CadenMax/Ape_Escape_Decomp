#include "ctx.h"

typedef struct Struct80091950_Item {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ u16 unk4;
    /* 0x06 */ u16 unk6;
    /* 0x08 */ u16 unk8;
    /* 0x0A */ u16 unkA;
    /* 0x0C */ u16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ u16 unk12;
    /* 0x14 */ u16 unk14;
    /* 0x16 */ u16 unk16;
    /* 0x18 */ u16 unk18;
    /* 0x1A */ u16 unk1A;
    /* 0x1C */ u16 unk1C;
    /* 0x1E */ u16 unk1E;
    /* 0x20 */ u16 unk20;
    /* 0x22 */ u16 unk22;
    /* 0x24 */ u16 unk24;
    /* 0x26 */ u16 unk26;
    /* 0x28 */ u16 unk28;
    /* 0x2A */ u16 unk2A;
    /* 0x2C */ u16 unk2C;
    /* 0x2E */ u16 unk2E;
    /* 0x30 */ u16 unk30;
    /* 0x32 */ u16 unk32;
    /* 0x34 */ u16 unk34;
    /* 0x36 */ u16 unk36;
} Struct80091950_Item;

typedef struct Struct80091950 {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
} Struct80091950;

typedef struct Struct800EC410 {
    /* 0x0000 */ u8 unk0[0x8214];
    /* 0x8214 */ Struct80091950_Item *unk8214;
} Struct800EC410;

extern Struct800EC410 D_800EC410;

extern void func_80091BD0(Struct80091950_Item *, Struct80091950 *);

s32 func_80091950(Struct80091950 *arg0) {
    Struct80091950_Item *temp;

    temp = &D_800EC410.unk8214[arg0->unk4];
    temp->unk18 = (temp->unk18 & 0xFFF0) | 1;
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    temp->unk32 = temp->unk6;
    temp->unk34 = temp->unk8;
    temp->unk36 = temp->unkA;
    if (temp->unkE >= 0) {
        func_80091BD0(temp, arg0);
    }
    return 0;
}
