#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;

extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void Zako_LoadModel_80052058(Zako *, s32);

void ZakoAI_Type52_TurnToPlayer_8013FF1C(Zako *arg0) {
    s32 temp;
    s32 rem;
    s32 diff;

    Obj_TurnToward_8005687C(arg0, (s16) (D_800EC2A0_player.posX - (u16)arg0->posX),
                  (s16) (D_800EC2A0_player.posZ - (u16)arg0->posZ), 0, arg0->turnSpeed);

    if (arg0->turnLeft != 0) {
        temp = (arg0->heading + arg0->turnStep) + 0x1000;
        rem = temp % 0x1000;
        diff = arg0->orbitAngle - rem;
        if (diff >= 0) {
            if (diff < 0x2AB) {
            } else {
                goto clear;
            }
        } else if ((rem - arg0->orbitAngle) >= 0x2AB) {
clear:
            arg0->turnLeft = 0;
        }
    }

    if (Player_WithinXZ_80057114(arg0->homeX, arg0->homeZ, arg0->searchRadius) == 0) {
        arg0->state = 7;
        if (arg0->anim != 0) {
            arg0->anim = 3;
            arg0->animFrame = arg0->animTable[6];
        }
        arg0->turnSpeed = 0x16;
        Zako_LoadModel_80052058(arg0, 0x52);
    }
}
