#include "ctx.h"
#include "zako.h"

typedef struct Frame {
    u16 start;                          // Zako.animTable entry: first frame
    u16 unk2;
} Frame;

extern s32 ZakoAI_Type38_OnGround_8013E6DC(Zako *);
extern s32 ZakoAI_Type38_PlayerNearHome_8013E70C(Zako *);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern s32 ZakoAI_Type38_AtHome_8013E73C(Zako *);
extern void ZakoAI_Type38_Leap_8013E4FC(Zako *);
extern void ZakoAI_Type38_SnapHome_8013E778(Zako *);
extern s32 Zako_UpdateLeap_800572EC(Zako *);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void Obj_Countdown_800558AC(Zako *, s32);
extern void ZakoAI_Type38_AddHitSphere_8013E5E8(Zako *);

void ZakoAI_Type38_Hop_8013E7CC(Zako *z) {
    if (ZakoAI_Type38_OnGround_8013E6DC(z) != 0) {
        if (ZakoAI_Type38_PlayerNearHome_8013E70C(z) != 0) {
            Zako_TurnToPlayer_8005698C(z);
            z->unkA8 = 1;
        } else {
            Obj_TurnToward_8005687C(z, (s16)(z->homeX - z->posX), (s16)(z->homeZ - z->posZ), 0, z->turnSpeed);
            z->unkA8 = 0;

            if (ZakoAI_Type38_AtHome_8013E73C(z) != 0) {
                z->state = 5;
                z->anim = 4;
                z->animFrame = ((Frame *)z->animTable)[4].start;
            }
        }

        if (z->animFrame == ((Frame *)z->animTable)[z->anim].start + 8) {
            ZakoAI_Type38_Leap_8013E4FC(z);
        }
    } else {
        z->velY = z->velY + z->unkA8;
        ZakoAI_Type38_SnapHome_8013E778(z);

        if (z->unkDD == 0) {
            if (Zako_UpdateLeap_800572EC(z) != 0) {
                z->unkDD = 1;
            }
        }
    }

    if (Zako_PopHitResult_8005830C(z, 0) == 6) {
        z->state = 4;
        Obj_Countdown_800558AC(z, 0x1E);
    } else {
        ZakoAI_Type38_AddHitSphere_8013E5E8(z);
    }
}
