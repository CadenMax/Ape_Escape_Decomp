#include "ctx.h"

typedef struct Obj {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u16 unkE;
    s16 unk10;
    u16 unk12;
    u16 pad14[8];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 pad2A[4];
    u16 unk32;
    u16 unk34;
    u16 unk36;
} Obj;

typedef struct Actor {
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
} Actor;

extern u8 D_800EC410[];
extern s16 func_80092404(Actor *, Obj *, s32, s32);
extern void func_80091CE4(s32, s16, s16);

s32 func_8014090C(Actor *arg0) {
    u8 *base;
    Obj *obj;
    s32 tmp4;
    s32 tmp6;

    base = D_800EC410;
    obj = *(Obj **)(base + 0x8214) + arg0->unk4;
    obj->unk24 = obj->unk0;
    obj->unk26 = obj->unk2;
    tmp4 = obj->unk4;
    obj->unk28 = tmp4;
    tmp6 = obj->unk6;
    obj->unk32 = tmp6;
    obj->unk34 = obj->unk8;
    obj->unk36 = obj->unkA;
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    arg0->unk16 = 0;
    obj->unk10 = func_80092404(arg0, obj, tmp4, tmp6);
    if (arg0->unk8 == 1) {
        func_80091CE4(3, arg0->unkC, arg0->unk16);
    } else {
        func_80091CE4(2, arg0->unkC, arg0->unk16);
    }
    return 0;
}
