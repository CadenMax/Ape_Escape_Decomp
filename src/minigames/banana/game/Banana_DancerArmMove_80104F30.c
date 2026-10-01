#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 unkB;
    s8 unkC;
    u8 unkD;
} Fade;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6[5];
} Blink;

typedef struct {
    u8 pad0[0x210];
    Fade fade[2];
    Blink blink[2];
    u8 pad242[0x248 - 0x242];
    u8 unk248;
} Obj;

void Banana_DancerArmMove_80104F30(Obj *o, s32 i) {
    if (--o->fade[i].unkC <= 0) {
        o->fade[i].unk0 = 0;
        o->blink[i].unk1 = 1;
        o->blink[i].unk5 = 0;
        o->blink[i].unk4 = 2;
        o->fade[i].unk1 = o->fade[i].unk2;
        o->fade[i].unk8 = o->fade[i].unk6;
        o->fade[i].unk9 = o->fade[i].unk7;
    } else {
        o->fade[i].unk8 += o->fade[i].unkA;
        o->fade[i].unk9 += o->fade[i].unkB;
    }
    o->fade[i].unk3 = o->fade[i].unk8;
    o->fade[i].unk4 = o->fade[i].unk9;
}

s32 func_80104FEC(Obj *o) {
    return o->unk248;
}

Blink *func_80104FF8(Obj *o, s32 i) {
    return &o->blink[i];
}
