#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    s16 unk32;
    s16 unk34;
    s16 unk36;
} Struct38;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} Struct18;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} StructArg;

typedef struct {
    u8 unk0[0x8214];
    Struct38 *unk8214;
    u8 unk8218[0x10];
    Struct18 *unk8228;
} StructBig;

extern StructBig D_800EC410;
extern s16 func_80092404(StructArg *, Struct38 *);

s32 func_80092090(StructArg *arg0) {
    Struct38 *ptr;
    Struct18 *slot;

    ptr = &D_800EC410.unk8214[arg0->unk4];
    ptr->unk1C = -1;
    ptr->unk24 = ptr->unk0;
    ptr->unk26 = ptr->unk2;
    ptr->unk28 = ptr->unk4;
    ptr->unk32 = ptr->unk6;
    ptr->unk34 = ptr->unk8;
    ptr->unk36 = ptr->unkA;
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    arg0->unk16 = 0;
    if ((arg0->unkA & 0xFF) != 0xFF) {
        slot = D_800EC410.unk8228 + (arg0->unkA & 0xFF);
        slot->unk6 = arg0->unkE * 2;
    }
    if ((arg0->unkA >> 8) != 0xFF) {
        slot = D_800EC410.unk8228 + (arg0->unkA >> 8);
        slot->unk6 = arg0->unkE * 2;
    }
    ptr->unk10 = func_80092404(arg0, ptr);
    return 0;
}
