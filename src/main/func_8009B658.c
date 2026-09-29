#include "ctx.h"

typedef struct Struct80090FEC {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Struct80090FEC;

typedef struct Item {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s8 pad[0x2C];
} Item;

typedef struct StructEC410 {
    s8 pad[0x8214];
    Item *unk8214;
} StructEC410;

typedef struct StructB4E84 {
    s8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s8 pad30[0x30];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    s8 pad66[0xA];
    Item *unk70;
    s32 unk74;
    s16 unk78;
    s16 unk7A;
    s16 unk7C;
    s16 unk7E;
    s16 unk80;
    s16 unk82;
    s16 unk84;
    s16 unk86;
    s32 unk88;
} StructB4E84;

extern StructEC410 D_800EC410;
extern StructB4E84 *D_800B4E84;
extern s32 D_800F51E0_gadgets[4];

extern s16 func_8002FB70(s32);
extern s16 func_8002FC40(s32);

void func_8009B658(s32 arg0, s32 arg1, s32 arg2, Struct80090FEC *arg3) {
    StructB4E84 *ptr;
    Item *item;
    s16 temp;

    ptr = D_800B4E84;
    ptr->unk70 = &D_800EC410.unk8214[arg1];
    ptr->unk74 = arg1;
    temp = func_8002FB70(arg2);
    ptr->unk60 = temp;
    ptr->unk80 = temp;
    temp = func_8002FC40(arg2);
    item = ptr->unk70;
    ptr->unk64 = temp;
    ptr->unk84 = temp;
    ptr->unk62 = 0;
    ptr->unk82 = 0;
    ptr->unk88 = arg0;
    temp = item->unk0;
    ptr->unk24 = temp;
    ptr->unk78 = temp;
    temp = item->unk2;
    ptr->unk28 = temp;
    ptr->unk7A = temp;
    temp = item->unk4;
    ptr->unk2C = temp;
    ptr->unk7C = temp;

    switch (arg0) {
    case 1:
        D_800F51E0_gadgets[0] |= 4;
        ptr->unk70->unk6 = 0x80;
        ptr->unk70->unk8 = 0xC0;
        ptr->unk70->unkA = 0x80;
        break;
    case 2:
        D_800F51E0_gadgets[0] |= 8;
        ptr->unk70->unk6 = 0x80;
        ptr->unk70->unk8 = 0x80;
        ptr->unk70->unkA = 0x80;
        break;
    }
}
