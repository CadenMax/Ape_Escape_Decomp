#include "ctx.h"

typedef struct Obj {
    s8 pad0[0xE];
    s16 unkE;
    s8 pad10[0x8];
    u16 unk18;
    s8 pad1A[0x18];
    s16 unk32;
    s8 pad34[0x4];
} Obj;

typedef struct Ent {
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
} Ent;

typedef struct Thing {
    s8 pad0[0x16];
    u16 unk16;
    s8 pad18[0x8];
} Thing;

extern u8 D_800EC410[];
extern Thing *D_800B4E24;

extern void func_8013E54C(Obj *);

s32 func_8013E3A4(Ent *arg0) {
    Obj *obj;
    s16 idx;
    u8 *base;

    base = D_800EC410;
    obj = &(*(Obj **)(base + 0x8214))[arg0->unk4];
    obj->unk18 = (obj->unk18 & 0xFFF0) | 1;
    arg0->unk6 = 0;
    arg0->unk2 = arg0->unk14;
    if (arg0->unk8 == 0) {
        idx = obj->unkE;
        if (idx >= 0) {
            D_800B4E24[idx].unk16 = 0;
        }
    }
    if (arg0->unk14 == 1) {
        idx = obj->unkE;
        if (idx >= 0) {
            D_800B4E24[idx].unk16 = 0xFFFF;
        }
        arg0->unk2 = 2;
        while (obj->unk32 < arg0->unkC * 2 + 1) {
            func_8013E54C(obj);
        }
    }
    return 0;
}
