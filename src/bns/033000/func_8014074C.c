#include "ctx.h"

typedef struct Sub8014074C {
    u8 pad0[4];
    u16 unk4;
} Sub8014074C;

typedef struct Obj8014074C {
    u8 pad0[0x44];
    s16 unk44;
    u8 pad46[2];
    s16 unk48;
    s16 unk4A;
    u8 pad4C[0x10];
    s16 unk5C;
    u8 pad5E[0x1F];
    s8 unk7D;
    u8 pad7E[1];
    s8 unk7F;
    u8 pad80[8];
    Sub8014074C *unk88;
    u8 pad8C[0xE];
    u16 unk9A;
    u8 pad9C[4];
    s16 unkA0;
    u8 padA2[0xE];
    s16 unkB0;
    u8 padB2[0x16];
    s8 unkC8;
    u8 padC9[4];
    s8 unkCD;
    u8 padCE[0xE];
    s8 unkDC;
    u8 padDD[3];
    s32 unkE0;
} Obj8014074C;

extern void Obj_Countdown_800558AC(Obj8014074C *, s32);
extern void func_80051E54(Obj8014074C *);

void func_8014074C(Obj8014074C *obj) {
    s16 temp;

    temp = obj->unk9A;
    obj->unk44 = 0xC8;
    obj->unkB0 = 0x5B;
    obj->unk4A = -0x7EFD;
    obj->unkCD = 5;
    obj->unk7D = 8;
    obj->unkC8 = 0xE;
    obj->unkDC = 1;
    obj->unk7F = 1;
    obj->unkA0 = 0;
    obj->unk48 = 0;
    obj->unkE0 &= ~0x1000;
    obj->unk5C = obj->unk88->unk4;
    Obj_Countdown_800558AC(obj, (s16)(temp % 60) + 60);
    func_80051E54(obj);
}
