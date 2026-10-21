#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 start;                          // animTable entry start frame
    u16 end;                            // animTable entry end frame
} Entry;

extern s32 D_80141154_type04SmashPending;

extern void ZakoAI_Type04_Init_8013D95C(Zako *);
extern void Zako_EmptyStub_80058154(Zako *, s32);
extern void ZakoAI_Type04_StepSounds_8013D5A4(Zako *);
extern void ZakoAI_Type04_Nop_8013D1B0(Zako *);
extern void Zako_FollowPath_800585F0(Zako *, s32, s32, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void ZakoAI_Type04_LookForSpike_8013D8AC(Zako *);
extern void ZakoAI_Type04_StartAlert_8013D7D4(Zako *);
extern s16 ZakoAI_Type04_ChasePath_8013D6C4(Zako *, s32, s32, s32);
extern s32 ZakoAI_Type04_CheckSight_8013D648(Zako *, s32, s32);
extern void ZakoAI_Type04_StartBrake_8013D80C(Zako *);
extern void ZakoAI_Type04_HandleHits_8013D260(Zako *);
extern void Zako_SpawnEffect_80057524(Zako *, s32, s32, s32, s32);
extern s16 Zako_IsNearPathPoint_8005848C(Zako *, s32 *, s32, s32);
extern void ZakoAI_Type04_AttackHit_8013D468(Zako *);

// A path walker (life 4) that charges Spike on sight. The help text says the T-Rex "won't be hurt by your
// weapons" (PAL .bin 0x2AB55B), and here only hit result 0xA takes a life (ZakoAI_Type04_HandleHits_8013D260).
// This type is the T-Rex: seen in PCSX-Redux in room 0x04, where it charges and rams its head into the rock step,
// and HandleHits plays the smash (in-game tests round 4, 2026-10-09-ingame-tests-round4/S3-verdicts.tsv). The room data agrees: the
// T-Rex letter (message 37) is room 0x04's MessageObj and room 0x04's .ZED places only type 0x04 plus three type 0x2F.
// At life 0 it sets status 1.
void ZakoAI_Type04_Update_8013DA44(Zako *obj) {
    s32 t;
    s32 t2;

    if (!((obj->flags.w >> 3) & 1)) {
        ZakoAI_Type04_Init_8013D95C(obj);
        obj->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(obj, obj->radius);

    if (obj->monkeySignal == 4) {
        obj->life = 0;
        obj->monkeySignal = 0;
    }

    obj->turnSpeed = 0x2D;
    ZakoAI_Type04_StepSounds_8013D5A4(obj);
    ZakoAI_Type04_Nop_8013D1B0(obj);

    switch (obj->state) {
    case 1:
        Zako_FollowPath_800585F0(obj, 0x14, 0, 1);
        Obj_ApplyVelocity_80055510(obj);

        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            ZakoAI_Type04_LookForSpike_8013D8AC(obj);
        }
        break;
    case 6:
        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].end) {
            t = -obj->dir.vx;
            t2 = -obj->dir.vz;
            obj->dir.vx = t;
            obj->dir.vz = t2;
            obj->heading = (obj->heading + 0x800) % 0x1000;
            ZakoAI_Type04_StartAlert_8013D7D4(obj);
        }
        break;
    case 2:
        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].end) {
            obj->state = 3;
            obj->anim = 1;
            obj->animFrame = ((Entry *)obj->animTable)[1].start;
        }
        break;
    case 3:
        if (ZakoAI_Type04_ChasePath_8013D6C4(obj, 0x3E, 0x12C, 0) != 0 || ZakoAI_Type04_CheckSight_8013D648(obj, 0xA00, 0) == 0) {
            ZakoAI_Type04_StartBrake_8013D80C(obj);
        } else {
            ZakoAI_Type04_HandleHits_8013D260(obj);
        }
        break;
    case 4:
        ZakoAI_Type04_HandleHits_8013D260(obj);
        Obj_ApplyVelocity_80055510(obj);
        Zako_SpawnEffect_80057524(obj, 6, 0, 0, 0);

        if (obj->anim == 8 && obj->animFrame == ((Entry *)obj->animTable)[obj->anim].end) {
            obj->anim = 3;
            obj->animFrame = ((Entry *)obj->animTable)[3].start;
        }

        if (obj->countdown == 0 || --obj->countdown == 0 || Zako_IsNearPathPoint_8005848C(obj, &obj->posX, 0x32, obj->pathIdx) != 0) {
            obj->state = 5;
            obj->velZ = 0;
            obj->velY = 0;
            obj->velX = 0;
            obj->anim = 9;
            obj->animFrame = ((Entry *)obj->animTable)[9].start;
        }
        break;
    case 5:
        if (obj->anim == 9) {
            ZakoAI_Type04_HandleHits_8013D260(obj);
        }

        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].end) {
            obj->state = 1;
            obj->anim = 0;
            obj->animFrame = ((Entry *)obj->animTable)[0].start;

            if (D_80141154_type04SmashPending != 0) {
                D_80141154_type04SmashPending = 0;
                Obj_Countdown_800558AC(obj, 0x5A);
            }
        }
        break;
    case 8:
        ZakoAI_Type04_AttackHit_8013D468(obj);

        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].end) {
            obj->state = 1;
            obj->anim = 0;
            obj->animFrame = ((Entry *)obj->animTable)[0].start;
        }
        break;
    }

    if (obj->life == 0) {
        obj->status = 1;
    }
}
