#include "ctx.h"
#include "zako.h"

typedef struct Unk8013D454Sub {
    u16 pt0X;                           // path point 0 x
    u16 unk02;
    u16 pt0Z;                           // path point 0 z
    u16 unk06;
    u16 unk08;
    u16 unk0A;
    u16 unk0C;
    u16 unk0E;
    u16 pt2X;                           // path point 2 x
    u16 unk12;
    u16 pt2Z;                           // path point 2 z
} Unk8013D454Sub;

extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);

void ZakoAI_Type29_FaceAlongPath_8013D454(Zako *z) {
    Unk8013D454Sub *sub = z->path;

    Obj_TurnToward_8005687C(z, sub->pt2X - sub->pt0X, sub->pt2Z - sub->pt0Z, 0, z->turnSpeed);
}
