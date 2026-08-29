#include "ctx.h"

typedef struct Obj {
    char pad0[0x18];
    u16 unk18;
    char pad1A[0x38 - 0x1A];
} Obj;

typedef struct Entry {
    char pad0[0x12];
    u16 unk12;
    s16 unk14;
    s16 unk16;
    char pad18[0x20 - 0x18];
} Entry;

typedef struct Thing {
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
} Thing;

typedef struct Big {
    char pad0[0x8214];
    Obj *unk8214;
} Big;

extern Big D_800EC410;
extern Entry *D_800B4E24;

extern void func_8004BD2C(Obj *);
extern s16 func_800879B8(s32, s32);

s32 func_8014039C(Thing *arg0) {
    s32 temp;
    Obj *obj;

    obj = D_800EC410.unk8214 + arg0->unk4;
    temp = arg0->unkC;
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    if (temp >= 0) {
        arg0->unk8 = D_800B4E24[temp].unk12;
    }
    arg0->unk14 = arg0->unkA;
    if (arg0->unkA == 0) {
        arg0->unk2 = 1;
        D_800B4E24[arg0->unkC].unk16 = 0;
        obj->unk18 |= 0x8000;
        func_8004BD2C(obj);
    } else {
        arg0->unk14 = func_800879B8(1, 0xB1);
        arg0->unk16 = func_800879B8(1, 0xB2);
    }
    return 0;
}
