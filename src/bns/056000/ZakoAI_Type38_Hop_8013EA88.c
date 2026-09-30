#include "ctx.h"
#include "zako.h"

typedef struct Sub8013 {
    u16 unk0;
    u16 unk2;
} Sub8013;

extern s32 ZakoAI_Type38_OnGround_8013E998(Zako *);
extern s32 ZakoAI_Type38_PlayerNearHome_8013E9C8(Zako *);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern s32 ZakoAI_Type38_AtHome_8013E9F8(Zako *);
extern void ZakoAI_Type38_Leap_8013E7B8(Zako *);
extern void ZakoAI_Type38_SnapHome_8013EA34(Zako *);
extern s32 Zako_UpdateLeap_800572EC(Zako *);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void Obj_Countdown_800558AC(Zako *, s32);
extern void ZakoAI_Type38_AddHitSphere_8013E8A4(Zako *);

void ZakoAI_Type38_Hop_8013EA88(Zako *arg0) {
    if (ZakoAI_Type38_OnGround_8013E998(arg0) != 0) {
        if (ZakoAI_Type38_PlayerNearHome_8013E9C8(arg0) != 0) {
            Zako_TurnToPlayer_8005698C(arg0);
            arg0->unkA8 = 1;
        } else {
            Obj_TurnToward_8005687C(arg0, (s16)(arg0->homeX - arg0->posX), (s16)(arg0->homeZ - arg0->posZ), 0, arg0->turnSpeed);
            arg0->unkA8 = 0;
            if (ZakoAI_Type38_AtHome_8013E9F8(arg0) != 0) {
                arg0->state = 5;
                arg0->anim = 4;
                arg0->animFrame = ((Sub8013 *)arg0->animTable)[4].unk0;
            }
        }
        if (arg0->animFrame == ((Sub8013 *)arg0->animTable)[arg0->anim].unk0 + 8) {
            ZakoAI_Type38_Leap_8013E7B8(arg0);
        }
    } else {
        arg0->velY = arg0->velY + arg0->unkA8;
        ZakoAI_Type38_SnapHome_8013EA34(arg0);
        if (arg0->unkDD == 0) {
            if (Zako_UpdateLeap_800572EC(arg0) != 0) {
                arg0->unkDD = 1;
            }
        }
    }
    if (Zako_PopHitResult_8005830C(arg0, 0) == 6) {
        arg0->state = 4;
        Obj_Countdown_800558AC(arg0, 0x1E);
        return;
    }
    ZakoAI_Type38_AddHitSphere_8013E8A4(arg0);
}
