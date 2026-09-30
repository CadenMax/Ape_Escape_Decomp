#include "ctx.h"
#include "zako.h"

extern s32 ZakoAI_Type67_ParentAlive_8013FBD4(void);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern void ZakoAI_Type67_InitSize_8013FA08(Zako *);
extern void func_80058154(Zako *, s16);
extern void ZakoAI_Type67_Split_8013FCE4(Zako *);
extern void ZakoAI_Type67_UpdateViewRadius_8013FD80(Zako *);
extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);
extern void Zako_ChasePlayer_80055C20(Zako *, s32);
extern void Zako_Wander_80055DE0(Zako *, s32, s32);
extern void Zako_WalkSnap_80055480(Zako *);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void ZakoAI_Type67_Die_8013FD44(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);
extern void Zako_RunFromPlayer_80056148(Zako *, s32);
extern s32 Zako_UpdateLeap_800572EC(Zako *);
extern void ZakoAI_Type67_StepEffects_8013FDE0(Zako *);

void ZakoAI_Type67_Update_8013FE8C(Zako *arg0) {
    u8 temp_v1;

    if (!((arg0->flags.w >> 3) & 1)) {
        if (ZakoAI_Type67_ParentAlive_8013FBD4() != 0) {
            Zako_Kill_80051EB8(arg0, 0);
            return;
        }
        ZakoAI_Type67_InitSize_8013FA08(arg0);
        arg0->flags.w |= 8;
    }
    func_80058154(arg0, arg0->radius);
    if ((arg0->flags.w >> 0x14) & 1) {
        ZakoAI_Type67_Split_8013FCE4(arg0);
        arg0->flags.w &= 0xFFEFFFFF;
    }
    ZakoAI_Type67_UpdateViewRadius_8013FD80(arg0);
    temp_v1 = arg0->state;
    switch (temp_v1) {
    case 1:
        if (Zako_IsPlayerOutOfRange_8005656C(arg0, arg0->homeX, arg0->posY, arg0->homeZ, arg0->searchRadius) == 0) {
            Zako_ChasePlayer_80055C20(arg0, 0xE);
        } else {
            Zako_Wander_80055DE0(arg0, 0xE, 0);
        }
        Zako_WalkSnap_80055480(arg0);
        if (Zako_PopHitResult_8005830C(arg0, 0) == 6) {
            if (arg0->type == 0x69) {
                ZakoAI_Type67_Die_8013FD44(arg0);
            } else {
                arg0->state = 3;
                Obj_Countdown_800558AC(arg0, 0x3C);
            }
        } else {
            arg0->hit[0] = Zako_AddHitSphereNear_80058240(arg0, (s16) (arg0->radius + 0x32), (s16) arg0->posX,
                                        (s16) (arg0->posY - ((s16) arg0->viewRadius >> 1)),
                                        (s16) arg0->posZ, arg0->attack, arg0->collFlags);
        }
        break;
    case 3:
        Zako_RunFromPlayer_80056148(arg0, 0xE);
        Zako_WalkSnap_80055480(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->state = 1;
        }
        break;
    case 2:
        if (Zako_UpdateLeap_800572EC(arg0) != 0) {
            arg0->velZ = 0;
            arg0->velY = 0;
            arg0->velX = 0;
            arg0->state = 1;
            arg0->anim = 0;
            arg0->animFrame = *arg0->animTable;
        }
        break;
    }
    ZakoAI_Type67_StepEffects_8013FDE0(arg0);
}
