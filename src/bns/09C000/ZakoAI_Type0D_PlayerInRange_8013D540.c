#include "ctx.h"

typedef struct Unk8013D540 {
    char unk00[0x28];
    s32 unk28;
    char unk2C[0x9A - 0x2C];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    char unkA0[0x4];
    s16 unkA4;
} Unk8013D540;

extern s32 Zako_IsPlayerOutOfRange_8005656C(Unk8013D540 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

s32 ZakoAI_Type0D_PlayerInRange_8013D540(Unk8013D540 *arg0) {
    return Zako_IsPlayerOutOfRange_8005656C(arg0, arg0->unk9A, arg0->unk28, arg0->unk9E, arg0->unkA4) == 0;
}
