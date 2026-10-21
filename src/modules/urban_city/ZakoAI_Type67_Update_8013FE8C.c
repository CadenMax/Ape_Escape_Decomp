#include "ctx.h"
#include "zako.h"

extern s32 ZakoAI_Type67_ParentAlive_8013FBD4(void);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern void ZakoAI_Type67_InitSize_8013FA08(Zako *);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern void ZakoAI_Type67_Split_8013FCE4(Zako *);
extern void ZakoAI_Type67_UpdateHeight_8013FD80(Zako *);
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

void ZakoAI_Type67_Update_8013FE8C(Zako *z) {
    u8 state;

    if (!((z->flags.w >> 3) & 1)) {
        if (ZakoAI_Type67_ParentAlive_8013FBD4() != 0) { // takes z; it arrives through a0
            Zako_Kill_80051EB8(z, 0);
            return;
        }

        ZakoAI_Type67_InitSize_8013FA08(z);
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);

    if ((z->flags.w >> 0x14) & 1) {
        ZakoAI_Type67_Split_8013FCE4(z);
        z->flags.w &= 0xFFEFFFFF;
    }

    ZakoAI_Type67_UpdateHeight_8013FD80(z);
    state = z->state;
    switch (state) {
    case 1:
        if (Zako_IsPlayerOutOfRange_8005656C(z, z->homeX, z->posY, z->homeZ, z->searchRadius) == 0) {
            Zako_ChasePlayer_80055C20(z, 0xE);
        } else {
            Zako_Wander_80055DE0(z, 0xE, 0);
        }

        Zako_WalkSnap_80055480(z);

        if (Zako_PopHitResult_8005830C(z, 0) == 6) {
            if (z->type == 0x69) {
                ZakoAI_Type67_Die_8013FD44(z);
            } else {
                z->state = 3;
                Obj_Countdown_800558AC(z, 0x3C);
            }
        } else {
            z->hit[0] = Zako_AddHitSphereNear_80058240(z, (s16) (z->radius + 0x32), (s16) z->posX,
                                        (s16) (z->posY - ((s16) z->height >> 1)),
                                        (s16) z->posZ, z->attack, z->collFlags);
        }
        break;
    case 3:
        Zako_RunFromPlayer_80056148(z, 0xE);
        Zako_WalkSnap_80055480(z);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            z->state = 1;
        }
        break;
    case 2:
        if (Zako_UpdateLeap_800572EC(z) != 0) {
            z->velZ = 0;
            z->velY = 0;
            z->velX = 0;
            z->state = 1;
            z->anim = 0;
            z->animFrame = *z->animTable;
        }
        break;
    }

    ZakoAI_Type67_StepEffects_8013FDE0(z);
}
