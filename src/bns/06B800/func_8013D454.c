#include "ctx.h"

typedef struct Unk8013D454Sub {
    u16 unk00;
    u16 unk02;
    u16 unk04;
    u16 unk06;
    u16 unk08;
    u16 unk0A;
    u16 unk0C;
    u16 unk0E;
    u16 unk10;
    u16 unk12;
    u16 unk14;
} Unk8013D454Sub;

typedef struct Unk8013D454 {
    u8 pad00[0x90];
    Unk8013D454Sub *unk90;
    u8 pad94[0x1C];
    s16 unkB0;
} Unk8013D454;

extern void Obj_TurnToward_8005687C(Unk8013D454 *, s16, s16, s32, s32);

void func_8013D454(Unk8013D454 *arg0) {
    Unk8013D454Sub *sub = arg0->unk90;

    Obj_TurnToward_8005687C(arg0, sub->unk10 - sub->unk00, sub->unk14 - sub->unk04, 0, arg0->unkB0);
}
