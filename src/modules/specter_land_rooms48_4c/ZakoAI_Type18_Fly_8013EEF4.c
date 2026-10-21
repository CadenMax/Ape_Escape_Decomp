#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;

extern void Zako_StepSpeedRamp_80056DE4(Zako *, s32, s32, s32);
extern void Zako_WalkToXZ_80055AC0(Zako *, s32, s32, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);

void ZakoAI_Type18_Fly_8013EEF4(Zako *z, s32 arg1, s32 arg2) {
    if ((z->flags.h[1] & 1) == arg1) {
        Zako_StepSpeedRamp_80056DE4(z, 0x32, 0xA, 0);
    }

    if (arg2 != 0) {
        Zako_WalkToXZ_80055AC0(z, (s16)D_800EC2A0_player.posX, (s16)D_800EC2A0_player.posZ, (s32) ((u16)z->unkA8 << 0x10) >> 0x13);
        z->velY = (s16) ((D_800EC2A0_player.posY - z->posY) >> 2);
    } else {
        z->velY = 0;
        z->turnLeft = 0;
    }

    Obj_ApplyVelocity_80055510(z);
}
