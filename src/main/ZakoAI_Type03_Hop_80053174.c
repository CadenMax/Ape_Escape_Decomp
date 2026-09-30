#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;
extern s8 D_800E78B1;

extern void Obj_TurnToward_8005687C(Zako *arg0, s16 arg1, s16 arg2, s32 arg3, s16 arg4);
extern s32 Zako_FallToGround_800564AC(Zako *arg0);

// ZakoAI type 0x03 state 2: face player and fall; on landing start the chase (state 3) with turnSpeed from debug 'Homing'
void ZakoAI_Type03_Hop_80053174(Zako *arg0) {
    Obj_TurnToward_8005687C(arg0, D_800EC2A0_player.posX - arg0->posX, D_800EC2A0_player.posZ - arg0->posZ, 0, 0xB6);
    if (Zako_FallToGround_800564AC(arg0) != 0) {
        arg0->unkA8 = 0;
        arg0->flags.w = arg0->flags.w | 0x10000;
        if (arg0->type == 0x49) {
            arg0->turnSpeed = ((D_800E78B1 + 9) << 12) / 360;
        } else {
            arg0->turnSpeed = ((D_800E78B1 + 3) << 12) / 360;
        }
        arg0->state = 3;
        arg0->anim = 1;
        arg0->animFrame = arg0->animTable[2];
    }
    arg0->velY += 0xA;
}
