#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct EntitySub {
    u8 pad0[4];
    u16 unk4;
} EntitySub;

extern Player D_800EC2A0_player;

extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern void Zako_SpawnHitEffect_800573C0(Zako *, s32, s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type6F_Die_8013DF40(Zako *arg0) {
    arg0->state = 6;
    arg0->anim = 1;
    arg0->animFrame = ((EntitySub *)arg0->animTable)->unk4;
    Obj_TurnToward_8005687C(arg0, (s16)(D_800EC2A0_player.posX - arg0->posX), (s16)(D_800EC2A0_player.posZ - arg0->posZ), 0, 0x1000);
    Zako_SpawnHitEffect_800573C0(arg0, 0, 0, 0);
    Sound_PlaySE_800878D0(0x5F);
    Sound_PlaySE_800878D0(0x15);
    Obj_PlaySE_80055424(arg0, 0xB6);
}
