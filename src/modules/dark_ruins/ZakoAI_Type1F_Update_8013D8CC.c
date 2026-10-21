#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
} Entry;

extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern void Zako_EmptyStub_80058154(Zako *, s32);
extern void ZakoAI_Type1F_Die_8013D868(Zako *);
extern void ZakoAI_Type1F_HitSE_8013D834(Zako *);
extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);
extern s32 Zako_FollowPath_800585F0(Zako *, s32, s32, s32);
extern void ZakoAI_Type1F_StartReturn_8013D6CC(Zako *);
extern void ZakoAI_Type1F_Move_8013D738(Zako *);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s16, s16, s16, s32, s32);
extern void ZakoAI_Type1F_RandomSE_8013D6EC(Zako *);
extern void ZakoAI_Type1F_ReturnToStart_8013D764(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);

// ZAKO type 0x1F (D_800AF430_zakoHandlers[0x1F]): runs along its path with a hit sphere when Spike comes within searchRadius of home; at the path end, or after touching Spike (hit result 6: anim 2, SE 0xB1), it walks back to its start and waits 60 frames.
void ZakoAI_Type1F_Update_8013D8CC(Zako *obj) {
    if (!((obj->flags.w >> 3) & 1)) {
        obj->shadowSize = 0x50;
        obj->turnSpeed = 0x5B;
        obj->collFlags = -0x4000;
        obj->radius = 0x50;
        obj->hitAnim = 3;
        obj->kbIndex = 2;
        obj->size = 0xF;
        obj->life = 3;
        obj->weight = 0xA;
        obj->drops = 0;
        obj->anim = 0;
        obj->flags.w &= ~0x1000;
        obj->flags.w |= 0x200000;
        obj->animFrame = ((Entry *)obj->animTable)[0].start;

        if (obj->pathLen != 0) {
            Zako_WarpToPathPoint_80058658(obj, 0);
            Zako_FacePathPoint_8005868C(obj, 1);
        }

        obj->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(obj, obj->radius);

    if (obj->kbMode != 0) {
        return;
    }

    if ((obj->flags.w >> 20) & 1) {
        obj->flags.w &= ~0x100000;

        if (obj->life == 0) {
            ZakoAI_Type1F_Die_8013D868(obj);
            return;
        }
    }

    ZakoAI_Type1F_HitSE_8013D834(obj);

    switch (obj->state) {
    case 1:
        if (Zako_IsPlayerOutOfRange_8005656C(obj, obj->homeX, obj->posY, obj->homeZ, obj->searchRadius) == 0) {
            obj->state = 2;
            obj->anim = 1;
            obj->animFrame = ((Entry *)obj->animTable)[obj->anim].start;
            obj->pathIdx = 1;
            obj->flags.w |= 0x1000;
        }
        break;
    case 2:
        if (Zako_FollowPath_800585F0(obj, 0x32, 0, 1) != 0) {
            ZakoAI_Type1F_StartReturn_8013D6CC(obj);
        } else {
            ZakoAI_Type1F_Move_8013D738(obj);
        }

        if (Zako_PopHitResult_8005830C(obj, 0) == 6) {
            obj->state = 3;
            obj->anim = 2;
            obj->animFrame = ((Entry *)obj->animTable)[2].start;
            Obj_PlaySE_80055424(obj, 0xB1);
        } else {
            obj->hit[0] = Zako_AddHitSphereNear_80058240(obj, 0x82, obj->posX, obj->posY - 0x64, obj->posZ, 1, 0x202);
        }
        break;
    case 3:
        ZakoAI_Type1F_RandomSE_8013D6EC(obj);

        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].end) {
            ZakoAI_Type1F_StartReturn_8013D6CC(obj);
        }
        break;
    case 4:
        ZakoAI_Type1F_ReturnToStart_8013D764(obj);
        break;
    case 5:
        if (obj->turnLeft == 0 && obj->anim != 0) {
            obj->anim = 0;
            obj->animFrame = ((Entry *)obj->animTable)[0].start;
            Obj_Countdown_800558AC(obj, 0x3C);
            obj->flags.w &= ~0x1000;
        }

        if (Obj_Countdown_800558AC(obj, -1) == 0 && obj->anim == 0) {
            obj->state = 1;
        }
        break;
    }
}
