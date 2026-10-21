#include "ctx.h"
#include "zako.h"

typedef struct AnimStep {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
} AnimStep;

extern s32 ZakoAI_Type38_OnGround_8013D1E0(Zako *);
extern s32 ZakoAI_Type38_PlayerNearHome_8013D210(Zako *);
extern s32 ZakoAI_Type38_AtHome_8013D240(Zako *);
extern void ZakoAI_Type38_SnapHome_8013D27C(Zako *);
extern void ZakoAI_Type38_Leap_8013D000(Zako *);
extern void ZakoAI_Type38_AddHitSphere_8013D0EC(Zako *);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern s32 Zako_UpdateLeap_800572EC(Zako *);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void Obj_Countdown_800558AC(Zako *, s32);

void ZakoAI_Type38_Hop_8013D2D0(Zako *z) {
    if (ZakoAI_Type38_OnGround_8013D1E0(z) != 0) {
        if (ZakoAI_Type38_PlayerNearHome_8013D210(z) != 0) {
            Zako_TurnToPlayer_8005698C(z);
            z->unkA8 = 1;
        } else {
            Obj_TurnToward_8005687C(z, (s16)(z->homeX - z->posX), (s16)(z->homeZ - z->posZ), 0, z->turnSpeed);
            z->unkA8 = 0;

            if (ZakoAI_Type38_AtHome_8013D240(z) != 0) {
                z->state = 5;
                z->anim = 4;
                z->animFrame = ((AnimStep *)z->animTable)[4].start;
            }
        }

        if (z->animFrame == ((AnimStep *)z->animTable)[z->anim].start + 8) {
            ZakoAI_Type38_Leap_8013D000(z);
        }
    } else {
        z->velY = z->velY + z->unkA8;
        ZakoAI_Type38_SnapHome_8013D27C(z);

        if (z->unkDD == 0) {
            if (Zako_UpdateLeap_800572EC(z) != 0) {
                z->unkDD = 1;
            }
        }
    }

    if (Zako_PopHitResult_8005830C(z, 0) == 6) {
        z->state = 4;
        Obj_Countdown_800558AC(z, 30);
    } else {
        ZakoAI_Type38_AddHitSphere_8013D0EC(z);
    }
}
