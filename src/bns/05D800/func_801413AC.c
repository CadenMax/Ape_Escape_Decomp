#include "ctx.h"

typedef struct Actor {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
} Actor;

typedef struct Slot {
    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ u16 unk18;
    /* 0x1A */ u8 unk1A[0x18];
    /* 0x32 */ s16 unk32;
    /* 0x34 */ u8 unk34[4];
} Slot;

typedef struct Globals {
    /* 0x0000 */ u8 pad0[0x8214];
    /* 0x8214 */ Slot *unk8214;
} Globals;

extern Globals D_800EC410;

extern s32 func_800879B8(s32, s32);
extern s32 Sound_StopSE_80088144(s32, s32);

s32 func_801413AC(Actor *arg0) {
    Slot *slot;
    s16 state;

    slot = &D_800EC410.unk8214[arg0->unk4];
    state = arg0->unk2;
    if (state == 1) {
        if (slot->unk32 == state) {
            arg0->unk8 = func_800879B8(0, 0x7C);
        }
        if (slot->unk32 >= (arg0->unkC * 2) + 1) {
            slot->unk18 = (slot->unk18 & 0xFFF0) | 1;
            arg0->unk2 = 2;
            Sound_StopSE_80088144(0x7C, arg0->unk8);
        }
    }
    return 0;
}
