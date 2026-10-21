#include "ctx.h"
#include "zako.h"

typedef struct Sub8013 {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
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

void ZakoAI_Type38_Hop_8013EA88(Zako *z) {
    if (ZakoAI_Type38_OnGround_8013E998(z) != 0) {
        if (ZakoAI_Type38_PlayerNearHome_8013E9C8(z) != 0) {
            Zako_TurnToPlayer_8005698C(z);
            z->unkA8 = 1;
        } else {
            Obj_TurnToward_8005687C(z, (s16)(z->homeX - z->posX), (s16)(z->homeZ - z->posZ), 0, z->turnSpeed);
            z->unkA8 = 0;

            if (ZakoAI_Type38_AtHome_8013E9F8(z) != 0) {
                z->state = 5;
                z->anim = 4;
                z->animFrame = ((Sub8013 *)z->animTable)[4].start;
            }
        }

        if (z->animFrame == ((Sub8013 *)z->animTable)[z->anim].start + 8) {
            ZakoAI_Type38_Leap_8013E7B8(z);
        }
    } else {
        z->velY = z->velY + z->unkA8;
        ZakoAI_Type38_SnapHome_8013EA34(z);

        if (z->unkDD == 0) {
            if (Zako_UpdateLeap_800572EC(z) != 0) {
                z->unkDD = 1;
            }
        }
    }

    if (Zako_PopHitResult_8005830C(z, 0) == 6) {
        z->state = 4;
        Obj_Countdown_800558AC(z, 0x1E);
        return;
    }

    ZakoAI_Type38_AddHitSphere_8013E8A4(z);
}
