#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct EntitySub {
    u8 pad0[4];
    u16 anim1Start;                     // animTable[1].start
} EntitySub;

extern Player D_800EC2A0_player;

extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern void Zako_SpawnHitEffect_800573C0(Zako *, s32, s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type6F_Die_8013DF40(Zako *z) {
    z->state = 6;
    z->anim = 1;
    z->animFrame = ((EntitySub *)z->animTable)->anim1Start;
    Obj_TurnToward_8005687C(z, (s16)(D_800EC2A0_player.posX - z->posX), (s16)(D_800EC2A0_player.posZ - z->posZ), 0, 0x1000);
    Zako_SpawnHitEffect_800573C0(z, 0, 0, 0);
    Sound_PlaySE_800878D0(0x5F);
    Sound_PlaySE_800878D0(0x15);
    Obj_PlaySE_80055424(z, 0xB6);
}
