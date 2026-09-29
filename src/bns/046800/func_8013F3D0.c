#include "ctx.h"

typedef struct EntitySub {
    char pad0[4];
    s16 unk4;
} EntitySub;

typedef struct Entity {
    char pad0[0x44];
    s16 unk44;
    char pad46[2];
    s16 unk48;
    s16 unk4A;
    char pad4C[0x5C - 0x4C];
    s16 unk5C;
    char pad5E[0x7D - 0x5E];
    s8 unk7D;
    char pad7E[1];
    s8 unk7F;
    char pad80[0x88 - 0x80];
    EntitySub *unk88;
    char pad8C[0x9A - 0x8C];
    s16 unk9A;
    char pad9C[0xA0 - 0x9C];
    s16 unkA0;
    char padA2[0xB0 - 0xA2];
    s16 unkB0;
    char padB2[0xC8 - 0xB2];
    s8 unkC8;
    char padC9[4];
    s8 unkCD;
    char padCE[0xDC - 0xCE];
    s8 unkDC;
    char padDD[3];
    s32 unkE0;
} Entity;

extern void Obj_Countdown_800558AC(Entity *, s32);
extern void func_80051E54(Entity *);

void func_8013F3D0(Entity *arg0) {
    s16 temp;

    temp = arg0->unk9A;
    arg0->unk44 = 0xC8;
    arg0->unkB0 = 0x5B;
    arg0->unk4A = -0x7EFD;
    arg0->unkCD = 5;
    arg0->unk7D = 8;
    arg0->unkC8 = 0xE;
    arg0->unkDC = 1;
    arg0->unk7F = 1;
    arg0->unkA0 = 0;
    arg0->unk48 = 0;
    arg0->unkE0 &= ~0x1000;
    arg0->unk5C = arg0->unk88->unk4;
    Obj_Countdown_800558AC(arg0, (s16) (temp % 60) + 0x3C);
    func_80051E54(arg0);
}
