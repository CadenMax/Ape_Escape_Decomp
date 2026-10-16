#include "ctx.h"

typedef struct Unk8013D540 {
    char unk00[0x28];
    s32 posY;                           // 0x28 Zako.posY
    char unk2C[0x9A - 0x2C];
    s16 homeX;                          // 0x9A Zako.homeX
    s16 homeY;                          // 0x9C Zako.homeY
    s16 homeZ;                          // 0x9E Zako.homeZ
    char unkA0[0x4];
    s16 searchRadius;                   // 0xA4 Zako.searchRadius
} Unk8013D540;

extern s32 Zako_IsPlayerOutOfRange_8005656C(Unk8013D540 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

s32 ZakoAI_Type0D_PlayerInRange_8013D540(Unk8013D540 *z) {
    return Zako_IsPlayerOutOfRange_8005656C(z, z->homeX, z->posY, z->homeZ, z->searchRadius) == 0;
}
