#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;

extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern s32 Zako_IsInViewCone_800565E4(Zako *, s32, s32, s32, s32);

s32 ZakoAI_Type34_SeesPlayer_8013E044(Zako *arg0) {
    s32 var_s0;

    var_s0 = 0;
    if (Player_WithinXZ_80057114(arg0->posX, arg0->posZ, 0x1200) != 0) {
        var_s0 = Zako_IsInViewCone_800565E4(arg0, 0x5A, 0xB50,
                               (s16) (D_800EC2A0_player.posX - arg0->posX),
                               (s16) (D_800EC2A0_player.posZ - arg0->posZ)) != 0;
    }
    return var_s0;
}
