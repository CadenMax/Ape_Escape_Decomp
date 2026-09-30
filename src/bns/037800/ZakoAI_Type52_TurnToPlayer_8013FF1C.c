#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;

extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void Zako_LoadModel_80052058(Zako *, s32);

void ZakoAI_Type52_TurnToPlayer_8013FF1C(Zako *self) {
    s32 angle;
    s32 rem;
    s32 diff;

    Obj_TurnToward_8005687C(self, (s16) (D_800EC2A0_player.posX - (u16)self->posX),
                  (s16) (D_800EC2A0_player.posZ - (u16)self->posZ), 0, self->turnSpeed);

    if (self->turnLeft != 0) {
        angle = (self->heading + self->turnStep) + 0x1000;
        rem = angle % 0x1000;
        diff = self->orbitAngle - rem;
        if (diff >= 0) {
            if (diff < 0x2AB) {
            } else {
                goto clear;
            }
        } else if ((rem - self->orbitAngle) >= 0x2AB) {
clear:
            self->turnLeft = 0;
        }
    }

    if (Player_WithinXZ_80057114(self->homeX, self->homeZ, self->searchRadius) == 0) {
        self->state = 7;
        if (self->anim != 0) {
            self->anim = 3;
            self->animFrame = self->animTable[6];
        }
        self->turnSpeed = 0x16;
        Zako_LoadModel_80052058(self, 0x52);
    }
}
