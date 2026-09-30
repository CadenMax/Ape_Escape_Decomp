#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

extern void func_80058154(Zako *, s32);
extern void func_801413F8(Zako *);
extern void func_80141504(Zako *);
extern void func_801412C4(Zako *);
extern void func_801413AC(Zako *, s32);
extern s32 Zako_UpdateLeap_800572EC(Zako *);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s16, s16, s16, s32, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
void func_80141588(Zako *obj) {
    if (!((obj->flags.w >> 3) & 1)) {
        obj->unkA0 = 100;
        obj->turnSpeed = 0x5B;
        obj->unkCD = 1;
        obj->unk44 = 0x5A;
        obj->viewRadius = 0xA0;
        obj->size = 5;
        obj->drops = 1;
        obj->state = 1;
        obj->anim = 0;
        obj->animFrame = ((Entry *)obj->animTable)[0].unk0;
        obj->animFrame = ((Entry *)obj->animTable)[obj->anim].unk0 + (obj->slot * 17) % (((Entry *)obj->animTable)[obj->anim].unk2 - ((Entry *)obj->animTable)[obj->anim].unk0);
        obj->flags.w |= 8;
    }
    func_80058154(obj, obj->unk44);
    switch (obj->state) {
    case 1:
        func_801413F8(obj);
        func_80141504(obj);
        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].unk2) {
            obj->state = 2;
            obj->anim = 2;
            obj->animFrame = ((Entry *)obj->animTable)[2].unk0;
        }
        break;
    case 2:
        func_80141504(obj);
        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].unk0 + 7) {
            func_801412C4(obj);
        }
        break;
    case 3:
        if (++obj->unk8F == 2) {
            func_801413AC(obj, 0x68);
        }
        if (Zako_UpdateLeap_800572EC(obj) != 0) {
            obj->state = 4;
            obj->velY = 0;
            obj->velX >>= 1;
            obj->velZ >>= 1;
            func_801413AC(obj, 0x47);
        }
        if (((Entry *)obj->animTable)[obj->anim].unk0 + 0x1E < obj->animFrame) {
            Zako_AddHitSphereNear_80058240(obj, 0x6E, obj->posX, obj->posY - 0x50, obj->posZ, 0xA01, 0x203);
        }
        break;
    case 4:
        Obj_ApplyVelocity_80055510(obj);
        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].unk2) {
            obj->state = 1;
            obj->anim = 0;
            obj->animFrame = ((Entry *)obj->animTable)[0].unk0;
        }
        break;
    }
}
