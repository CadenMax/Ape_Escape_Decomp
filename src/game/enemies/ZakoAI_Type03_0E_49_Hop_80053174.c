#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;
extern s8 D_800E78B1_zakoHoming;

extern void Obj_TurnToward_8005687C(Zako *arg0, s16 arg1, s16 arg2, s32 arg3, s16 arg4);
extern s32 Zako_FallToGround_800564AC(Zako *arg0);

// ZakoAI types 0x03/0x0E/0x49 state 2: face player and fall; on landing start the chase (state 3) with turnSpeed from debug 'Homing' (+9 degrees for type 0x49, +3 for the others)
void ZakoAI_Type03_0E_49_Hop_80053174(Zako *z) {
    Obj_TurnToward_8005687C(z, D_800EC2A0_player.posX - z->posX, D_800EC2A0_player.posZ - z->posZ, 0, 0xB6);

    if (Zako_FallToGround_800564AC(z) != 0) {
        z->unkA8 = 0;
        z->flags.w = z->flags.w | 0x10000;

        if (z->type == 0x49) {
            z->turnSpeed = ((D_800E78B1_zakoHoming + 9) << 12) / 360;
        } else {
            z->turnSpeed = ((D_800E78B1_zakoHoming + 3) << 12) / 360;
        }

        z->state = 3;
        z->anim = 1;
        z->animFrame = z->animTable[2];
    }

    z->velY += 0xA;
}
