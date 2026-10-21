#include "ctx.h"
#include "zako.h"

typedef struct {
    u16 a, b;
} Key;

extern void Zako_EmptyStub_80058154(Zako *, s32);
extern s32 ZakoAI_Type0F_CanDrop_8013E7F4(Zako *);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s16, s16, s16, s16, s16);
extern s16 Zako_MoveAboveGround_80056400(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void ZakoAI_Type0F_CheckHit_8013E9C8(Zako *);
extern void ZakoAI_Type0F_CircleHome_8013E86C(Zako *);
extern void ZakoAI_Type0F_ResetWhenAway_8013E948(Zako *);
// ZAKO type 0x0F (level 27): starts at spawn y + 0x100; when Spike is below it (CanDrop) it drops (velY 4, +6 per frame) until Zako_MoveAboveGround reports ground (SE 0xA2), then circles home; resets when Spike is beyond 0xA00.
void ZakoAI_Type0F_Update_8013EA6C(Zako *obj) {
    if (!((obj->flags.w >> 3) & 1)) {
        obj->attack = 1;
        obj->shadowSize = 0x32;
        obj->turnSpeed = 0x5B;
        obj->collFlags = -0x7DFD;
        obj->radius = 0x58;
        obj->height = 0x114;
        obj->hitAnim = 4;
        obj->drops = 0;
        obj->state = 1;
        obj->anim = 0;
        obj->animFrame = ((Key *)obj->animTable)[0].a;
        obj->posY = obj->homeY + 0x100;
        obj->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(obj, obj->radius);

    switch (obj->state) {
    case 1:
        if (ZakoAI_Type0F_CanDrop_8013E7F4(obj)) {
            obj->state = 2;
            obj->anim = 1;
            obj->animFrame = ((Key *)obj->animTable)[1].a;
            obj->velY = 4;
            obj->hit[0] = Zako_AddHitSphereNear_80058240(obj, 1, obj->posX, obj->posY, obj->posZ, obj->attack, obj->collFlags);
        }
        break;
    case 2:
        if (Zako_MoveAboveGround_80056400(obj, 0) == 0) {
            obj->state = 3;
            obj->anim = 2;
            obj->animFrame = ((Key *)obj->animTable)[2].a;
            Obj_PlaySE_80055424(obj, 0xA2);
        }

        obj->velY += 6;

        if (obj->anim == 1 && obj->animFrame == ((Key *)obj->animTable)[obj->anim].b) {
            obj->anim = 2;
            obj->animFrame = ((Key *)obj->animTable)[2].a;
        }
        break;
    case 3:
        ZakoAI_Type0F_CheckHit_8013E9C8(obj);
        ZakoAI_Type0F_CircleHome_8013E86C(obj);
        ZakoAI_Type0F_ResetWhenAway_8013E948(obj);
        break;
    case 4:
        if (obj->animFrame >= ((Key *)obj->animTable)[obj->anim].b) {
            obj->state = 3;
            obj->anim = 2;
            obj->animFrame = ((Key *)obj->animTable)[2].a;
        }
        break;
    }
}
