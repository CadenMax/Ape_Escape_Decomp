#include "ctx.h"
#include "zako.h"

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

extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);

void ZakoAI_Type29_FaceAlongPath_8013D454(Zako *arg0) {
    Unk8013D454Sub *sub = arg0->path;

    Obj_TurnToward_8005687C(arg0, sub->unk10 - sub->unk00, sub->unk14 - sub->unk04, 0, arg0->turnSpeed);
}
