#include "ctx.h"

typedef struct SoundObj {
    s16 unk0;
    s16 state;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
} SoundObj;

typedef struct Slot38 {
    u8 pad[0x38];
} Slot38;

typedef struct Slot18 {
    u8 pad[0x16];
    s16 unk16;
} Slot18;

typedef struct GlobalC410 {
    u8 pad[0x8214];
    Slot38 *slots;
    u8 pad2[0x10];
    Slot18 *ents;
} GlobalC410;

extern GlobalC410 D_800EC410;

extern s16 func_800879B8(s32 a, s32 b);
extern void func_80087C0C(s32 a, s32 b, s32 c, Slot38 *d);
extern void Sound_StopSE_80088144(s32 a, s32 b);
extern void func_80143E94(Slot38 *a, SoundObj *b);

s32 func_80143CC0(SoundObj *arg0, s32 arg1) {
    s32 var_a1;
    Slot38 *sp;
    Slot18 *ent;

    var_a1 = arg1;
    sp = &D_800EC410.slots[arg0->unk4];
    if (arg0->unkA >= 0) {
        ent = &D_800EC410.ents[arg0->unkA];
        var_a1 = ent->unk16;
    }

    switch (arg0->state) {
    case 0:
        if (var_a1 < arg0->unk6) {
            arg0->state = 2;
        } else {
            arg0->unk6 = var_a1;
            if (var_a1 >= 0x1000) {
                arg0->unk6 = 0x1000;
                arg0->state = 1;
                arg0->unk12 = arg0->unkC;
            }
        }
        break;
    case 1:
        if (--arg0->unk12 < 0) {
            arg0->state = 2;
        }
        break;
    case 2:
        arg0->unk6 -= arg0->unkE;
        if (arg0->unk6 < var_a1) {
            arg0->unk6 = var_a1;
            arg0->state = 0;
        } else if (arg0->unk6 < arg0->unk10) {
            arg0->unk6 = arg0->unk10;
            arg0->state = 0;
        }
        break;
    }

    if (arg0->unk6 != arg0->unk10) {
        if (arg0->unk14 < 0) {
            arg0->unk14 = func_800879B8(1, 0x7F);
        } else {
            func_80087C0C(0x7F, arg0->unk14, 0x1800, sp);
        }
    } else if (arg0->unk14 >= 0) {
        Sound_StopSE_80088144(0x7F, arg0->unk14);
        arg0->unk14 = -1;
    }
    func_80143E94(sp, arg0);
    return 0;
}
