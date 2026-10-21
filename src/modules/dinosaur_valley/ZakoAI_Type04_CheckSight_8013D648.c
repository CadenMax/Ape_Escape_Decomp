#include "ctx.h"

extern s32 Zako_SeesPlayer_800567D8(s32, s32, s32, s32);
extern s32 Zako_PlayerBehind_80056734(s32, s32, s32, s32);

s32 ZakoAI_Type04_CheckSight_8013D648(s32 z, s16 radius, s32 checkBehind) {
    s32 sight;

    sight = Zako_SeesPlayer_800567D8(z, 0x5A, 0xB50, radius);

    if (checkBehind != 0) {
        sight |= Zako_PlayerBehind_80056734(z, 0x5A, 0xB50, radius) * 2;
    }

    return sight;
}
