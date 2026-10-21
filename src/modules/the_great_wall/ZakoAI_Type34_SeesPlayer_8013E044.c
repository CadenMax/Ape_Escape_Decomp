#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;

extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern s32 Zako_IsInViewCone_800565E4(Zako *, s32, s32, s32, s32);

s32 ZakoAI_Type34_SeesPlayer_8013E044(Zako *z) {
    s32 seen;

    seen = 0;

    if (Player_WithinXZ_80057114(z->posX, z->posZ, 0x1200) != 0) {
        seen = Zako_IsInViewCone_800565E4(z, 0x5A, 0xB50,
                               (s16) (D_800EC2A0_player.posX - z->posX),
                               (s16) (D_800EC2A0_player.posZ - z->posZ)) != 0;
    }

    return seen;
}
