#include "ctx.h"

extern s32 Zako_SeesPlayer_800567D8(s32, s32, s32, s32);
extern s32 Zako_PlayerBehind_80056734(s32, s32, s32, s32);

s32 ZakoAI_Type04_CheckSight_8013D648(s32 arg0, s16 arg1, s32 arg2) {
    s32 var_s1;

    var_s1 = Zako_SeesPlayer_800567D8(arg0, 0x5A, 0xB50, arg1);
    if (arg2 != 0) {
        var_s1 |= Zako_PlayerBehind_80056734(arg0, 0x5A, 0xB50, arg1) * 2;
    }
    return var_s1;
}
