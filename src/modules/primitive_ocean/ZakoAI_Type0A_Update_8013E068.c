#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct Entry {
    u16 start;                          // animTable entry start frame
    u16 end;                            // animTable entry end frame
} Entry;

extern Player D_800EC2A0_player;
extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern void ZakoAI_Type0A_TurnAround_8013D850(Zako *);
extern s32 ZakoAI_Type0A_Patrol_8013DC34(Zako *, s32);
extern s32 ZakoAI_Type0A_CanCharge_8013D8BC(Zako *);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern s32 ZakoAI_Type0A_Lunge_8013DDA8(Zako *, s16);
extern void ZakoAI_Type0A_HitSphereAhead_8013DE0C(Zako *, s32, s32);
extern void ZakoAI_Type0A_AttackSE_8013DEA8(Zako *);
extern void ZakoAI_Type0A_Decelerate_8013DF8C(Zako *);
extern void ZakoAI_Type0A_FrontEffect_8013DF04(Zako *);
extern void ZakoAI_Type0A_BackOff_8013E004(Zako *);

void ZakoAI_Type0A_Update_8013E068(Zako *obj) {
    s16 t;
    s32 d;
    s32 k;

    if (!((obj->flags.w >> 3) & 1)) {
        obj->turnSpeed = 0x16;
        obj->shadowSize = 0x64;
        obj->radius = 0xC8;
        obj->attack = 1;
        obj->collFlags = -0x7EFF;
        obj->height = 0;
        obj->heading = 0;
        obj->unkA8 = 0;
        obj->flags.w &= ~0x1000;
        obj->flags.w |= 0x200;
        obj->searchRadius = obj->areaRadius;
        obj->areaRadius -= 0x190;
        obj->flags.w &= ~0x80000;

        if (obj->pathLen != 0) {
            Zako_WarpToPathPoint_80058658(obj, 0);
            Zako_FacePathPoint_8005868C(obj, 1);
            obj->pathIdx = 0;
            obj->turnSpeed = 0x5B;
        }

        ZakoAI_Type0A_TurnAround_8013D850(obj);
        obj->anim = 0;
        obj->animFrame = ((Entry *)obj->animTable)[0].start;
        obj->flags.w |= 8;
    }

    switch (obj->state) {
    case 1:
        if (obj->unkA8 != 0) {
            obj->unkA8 -= 20;
        }

        if (ZakoAI_Type0A_Patrol_8013DC34(obj, (obj->unkA8 >> 3) + 0x21) == 0 && ZakoAI_Type0A_CanCharge_8013D8BC(obj) != 0) {
            obj->state = 3;
            obj->anim = 2;
            obj->animFrame = ((Entry *)obj->animTable)[2].start;
        }
        break;
    case 3:
        d = ((Entry *)obj->animTable)[obj->anim].end;
        if (obj->animFrame < d - 0x19) {
            if (obj->pathLen == 0) {
                Obj_TurnToward_8005687C(obj, D_800EC2A0_player.posX - obj->posX, D_800EC2A0_player.posZ - obj->posZ, 0, 0x5B);
            }
        } else {
            k = obj->animFrame < d - 0xF ? (d - obj->animFrame) * 3 + 0x21 : 0x21;
            if (ZakoAI_Type0A_Lunge_8013DDA8(obj, k) != 0) {
                break;
            }

            ZakoAI_Type0A_HitSphereAhead_8013DE0C(obj, 0x190, 0xC8);
        }

        ZakoAI_Type0A_AttackSE_8013DEA8(obj);

        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].end) {
            obj->state = 4;
            obj->anim = 0;
            obj->animFrame = ((Entry *)obj->animTable)[0].start;
        }
        break;
    case 4:
        ZakoAI_Type0A_Lunge_8013DDA8(obj, 0x21);
        break;
    case 2:
        ZakoAI_Type0A_Decelerate_8013DF8C(obj);

        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].start + 0x23) {
            ZakoAI_Type0A_FrontEffect_8013DF04(obj);
            obj->state = 5;
            obj->unkA8 = 0x280;
        }
        break;
    case 5:
        ZakoAI_Type0A_BackOff_8013E004(obj);

        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].end) {
            ZakoAI_Type0A_TurnAround_8013D850(obj);
            obj->state = 1;
            obj->anim = 0;
            obj->animFrame = ((Entry *)obj->animTable)[0].start;
        }
        break;
    }
}
