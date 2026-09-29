#include "ctx.h"

typedef struct Unk88 {
    char pad0[8];
    u16 unk8;
} Unk88;

typedef struct Actor {
    char pad0[0x5C];
    s16 unk5C;
    char pad5E[0x7F - 0x5E];
    s8 unk7F;
    s8 unk80;
    char pad81[7];
    Unk88 *unk88;
} Actor;

extern void Obj_Countdown_800558AC(Actor *arg0, s32 arg1);

void func_8013EB00(Actor *arg0) {
    arg0->unk80 = 4;
    arg0->unk7F = 2;
    arg0->unk5C = arg0->unk88->unk8;
    Obj_Countdown_800558AC(arg0, 0x3C);
}
