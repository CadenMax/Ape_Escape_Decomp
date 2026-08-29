#include "ctx.h"

typedef struct Unk8013F1C0_Src {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u8  unk8[0x30];
} Unk8013F1C0_Src;

typedef struct Unk8013F1C0 {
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
} Unk8013F1C0;

typedef struct Big800EC410 {
    u8 pad0[0x8214];
    Unk8013F1C0_Src *unk8214;
} Big800EC410;

extern Big800EC410 D_800EC410;
extern s32 func_800879B8(s32, s32);

s32 func_8013F1C0(Unk8013F1C0 *arg0) {
    Unk8013F1C0_Src *ptr;

    ptr = D_800EC410.unk8214;
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    ptr += arg0->unkA;
    arg0->unkC = ptr->unk0;
    arg0->unkE = ptr->unk2;
    arg0->unk10 = ptr->unk4;
    arg0->unk14 = func_800879B8(1, 0xB2);
    return 0;
}
