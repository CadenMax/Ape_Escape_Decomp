#include "ctx.h"
#include "zako.h"

typedef struct {
    u16 start;                          // first frame of the animation
    u16 end;                            // last frame of the animation
} Range;


extern s8 D_800E78AC_zakoValue2;

extern void ZakoAI_Type03_0E_49_Init_8005339C();
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern void ZakoAI_Type03_0E_49_LeashToArea_80053508(Zako *);
extern void ZakoAI_Type03_0E_49_EndKnockback_80053460(Zako *);
extern void ZakoAI_Type03_0E_49_Wander_80053324(Zako *);
extern void ZakoAI_Type03_0E_49_WatchForPlayer_80053284(Zako *);
extern void ZakoAI_Type03_0E_49_Hop_80053174(Zako *);
extern void ZakoAI_Type03_0E_49_Chase_80053008(Zako *);
extern void ZakoAI_Type03_0E_49_UpdateHitSphere_80052E1C(Zako *);
extern void ZakoAI_Type03_0E_49_EnterGoHome_80052EF4(Zako *);
extern void ZakoAI_Type03_0E_49_WalkHome_80052D90(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void Zako_StepSpeedRamp_80056DE4(Zako *, s32, s32, s32);
extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern void Zako_RunFromPlayer_80056148(Zako *, s32);
extern void Zako_WalkOnGround_80056364(Zako *, s32);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern s32 Zako_FallToGround_800564AC(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_SetVelY_8005327C(Zako *, s32);
extern void ZakoAI_Type03_0E_49_StartLeap_800530F0(Zako *);
extern void Zako_ClampAnimFrame_800570F4(Zako *, s32);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void Zako_DisableCollision_80051E54(Zako *);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);
extern s32 Zako_UpdateLeap_800572EC(Zako *);
extern void Zako_EnableCollision_80051DEC(Zako *);
extern void Zako_SpawnEffect_80057524(Zako *, s32, s32, s32, s32);
extern void Zako_SetForwardVel_80056220(Zako *, s32);
extern void Zako_WalkSnap_80055480(Zako *);
extern void Zako_Defeat_80051F3C(Zako *);

// The handler for zako types 0x03, 0x0E, 0x49: D_800AF430_zakoHandlers[0x03], [0x0E], [0x49] all point here.
void ZakoAI_Type03_0E_49_80053570(Zako *p) {
    s32 v;
    Range *r;
    s32 a;

    if (!((p->flags.w >> 3) & 1)) {
        ZakoAI_Type03_0E_49_Init_8005339C();
        p->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(p, p->radius);
    ZakoAI_Type03_0E_49_LeashToArea_80053508(p);
    ZakoAI_Type03_0E_49_EndKnockback_80053460(p);

    switch (p->state) {
    case 1:
        ZakoAI_Type03_0E_49_Wander_80053324(p);
        ZakoAI_Type03_0E_49_WatchForPlayer_80053284(p);
        break;
    case 2:
        ZakoAI_Type03_0E_49_Hop_80053174(p);
        break;
    case 3:
        ZakoAI_Type03_0E_49_Chase_80053008(p);
        ZakoAI_Type03_0E_49_UpdateHitSphere_80052E1C(p);
        break;
    case 4:
        ZakoAI_Type03_0E_49_EnterGoHome_80052EF4(p);
        p->turnSpeed = 0x5B;
        break;
    case 5:
        ZakoAI_Type03_0E_49_WalkHome_80052D90(p);

        if (Obj_Countdown_800558AC(p, -1) == 0) {
            ZakoAI_Type03_0E_49_WatchForPlayer_80053284(p);
        }
        break;
    case 6:
        v = D_800E78AC_zakoValue2;
        if (v != 0) {
            v = -v;
        } else {
            v = -0x1E;
        }

        Zako_StepSpeedRamp_80056DE4(p, 0, 0, v);

        if (!(p->flags.h[1] & 1)) {
            p->posX -= (p->dir.vx * ((s16)p->unkA8 >> 3)) >> 12;
            p->posZ -= (p->dir.vz * ((s16)p->unkA8 >> 3)) >> 12;
            p->posY = Zako_GetGroundY_80056C78(p, 0, 0, 0);
        } else {
            p->state = 7;
        }

        if (p->countdown != 0) {
            p->countdown--;
        }
        break;
    case 7:
        Zako_RunFromPlayer_80056148(p, 8);
        Zako_WalkOnGround_80056364(p, 0x40);

        if (Obj_Countdown_800558AC(p, -1) == 0) {
            p->turnSpeed = 0x5B;
            p->state = 1;
        }
        break;
    case 10:
        Zako_TurnToPlayer_8005698C(p);

        if (Zako_FallToGround_800564AC(p) != 0) {
            p->unk8F++;
            Obj_PlaySE_80055424(p, 0x45);

            if (p->unk8F < 2) {
                Zako_SetVelY_8005327C(p, -0x34);
            } else {
                ZakoAI_Type03_0E_49_StartLeap_800530F0(p);
            }
        }

        p->velY += 10;
        break;
    case 11:
        Zako_ClampAnimFrame_800570F4(p, ((Range *)p->animTable)[p->anim].end);

        if (Zako_PopHitResult_8005830C(p, 0) == 6) {
            p->flags.w |= 1;
            Zako_DisableCollision_80051E54(p);
        }

        if (!(p->flags.w & 1)) {
            p->hit[0] = Zako_AddHitSphereNear_80058240(p, 0x5F, p->rootTrans[0], p->rootTrans[1], p->rootTrans[2], 1, 0x202);
        }

        if (Zako_UpdateLeap_800572EC(p) != 0) {
            r = (Range *)p->animTable;
            p->state = 12;
            p->anim = 3;
            a = r[3].start;
            p->turnSpeed = 0x5B;
            p->flags.w &= ~1;
            p->unkA8 = 0x50;
            p->animFrame = a;
            p->flags.w &= ~0x10000;
            Zako_EnableCollision_80051DEC(p);
            Obj_PlaySE_80055424(p, 0x45);
            Zako_SpawnEffect_80057524(p, 4, 0, 0, 0);
            p->radius = 0x5A;
            p->height = 0xE4;
        }
        break;
    case 12:
        if (!(p->flags.h[1] & 1)) {
            Zako_StepSpeedRamp_80056DE4(p, 0, 0, 2);
            Zako_SetForwardVel_80056220(p, (s16)p->unkA8 >> 3);
            Zako_WalkSnap_80055480(p);
        }

        if (p->animFrame >= ((Range *)p->animTable)[p->anim].end) {
            ZakoAI_Type03_0E_49_EnterGoHome_80052EF4(p);
        }
        break;
    }

    if (p->type == 0x49 && p->state != 11 && p->homeY + 0x266 < p->posY) {
        Zako_Defeat_80051F3C(p);
    }
}
