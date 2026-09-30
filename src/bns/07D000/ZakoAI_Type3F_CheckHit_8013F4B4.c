#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct Anim { u16 unk0; u16 unk2; } Anim;
typedef struct Pos3 { u16 unk0; u16 unk2; u16 unk4; u16 unk6; u16 unk8; u16 unkA; } Pos3;

extern Player D_800EC2A0_player;
extern Pos3 *Collision_GetShape_800721D0(int);
extern int Collision_GetType_80072214(int);
extern int Zako_PlayerBehind_80056734(Zako *, int, int, int);
extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitFX_80052884(Zako *);
extern void ZakoAI_Type3F_StopLoopSE_8013E8C4(Zako *);
extern void Obj_Countdown_800558AC(Zako *, int);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s16, int);
extern void Sound_PlaySE_800878D0(int);
extern void Zako_SpawnDeflectSparks_8005746C(Zako *, s16, s16, s16);

void ZakoAI_Type3F_CheckHit_8013F4B4(Zako *arg0) {
    Pos3 *sp;

    if ((arg0->contact >> 28) != 0xB) {
        return;
    }
    if (arg0->life == 0) {
        return;
    }
    if (arg0->state == 6) {
        return;
    }
    sp = Collision_GetShape_800721D0((u16)arg0->contact & 0xFFF);
    if (Collision_GetType_80072214((u16)arg0->contact & 0xFFF) != 2 && Zako_PlayerBehind_80056734(arg0, 0xB4, 0, 0) != 0) {
        arg0->unk8F = 0;
        arg0->turnSpeed = 0x5B;
        Zako_TakeHit_80052600(arg0);
        Zako_PlayHitFX_80052884(arg0);
        ZakoAI_Type3F_StopLoopSE_8013E8C4(arg0);
        if (arg0->life != 0) {
            arg0->state = 0x14;
            arg0->anim = arg0->hitAnim;
            arg0->animFrame = ((Anim *)arg0->animTable)[arg0->anim].unk0;
            arg0->prevAnim = arg0->anim;
        } else {
            arg0->state = 5;
            Obj_Countdown_800558AC(arg0, 0x1E);
            arg0->kbMode = 0;
        }
        Obj_TurnToward_8005687C(arg0, (s16)(arg0->posX - D_800EC2A0_player.posX), (s16)(arg0->posZ - D_800EC2A0_player.posZ), 0, 0x1000);
        return;
    }
    Sound_PlaySE_800878D0(0x67);
    Zako_SpawnDeflectSparks_8005746C(arg0, (s16)(sp->unk0 - arg0->posX), (s16)(arg0->posY - sp->unk4), (s16)(sp->unk8 - arg0->posZ));
}
