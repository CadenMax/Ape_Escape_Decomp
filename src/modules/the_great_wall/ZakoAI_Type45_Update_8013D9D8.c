#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 start;                          // first frame of the animation
    u16 end;                            // last frame of the animation
} Entry;

extern ZakoGen D_800E7860_zakoGen;

extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern void Zako_EmptyStub_80058154(Zako *, s32);
extern s8 Sound_AddLoopEntry_8008850C(s32, s32, s32 *);
extern void Zako_FollowPath_800585F0(Zako *, s32, s32, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void ZakoAI_Type45_AddHitSphere_8013D98C(Zako *);
extern void Sound_FreeLoopSlot_800881F8(s32);
extern void Zako_Kill_80051EB8(Zako *, s32);

void ZakoAI_Type45_Update_8013D9D8(Zako *obj) {
    if (!((obj->flags.w >> 3) & 1)) {
        obj->shadowSize = 0x190;
        obj->velZ = 0;
        obj->velY = 0;
        obj->velX = 0;
        obj->unk8F = 0;
        obj->radius = 1;
        obj->height = 0x320;
        obj->collFlags = -0x7EFD;
        obj->attack = 1;
        obj->orbitAngle = 0;
        obj->flags.w &= ~0x1000;
        obj->pathIdx = 1;
        obj->flags.w &= ~0x40;
        Zako_WarpToPathPoint_80058658(obj, 0);
        Zako_FacePathPoint_8005868C(obj, 1);
        obj->velY = 0x64;
        obj->homeY = obj->posY;
        obj->posY += 0x3E8;
        obj->state = 1;
        obj->anim = 0;
        obj->animFrame = ((Entry *)obj->animTable)[0].start;
        obj->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(obj, obj->radius);

    switch (obj->state) {
    case 1:
        obj->velY -= 7;
        obj->posY += obj->velY;
        if (obj->homeY >= obj->posY) {
            obj->posY = obj->homeY;
            obj->state = 2;
            obj->anim = 1;
            obj->animFrame = ((Entry *)obj->animTable)[1].start;
        }

        ZakoAI_Type45_AddHitSphere_8013D98C(obj);
        break;
    case 2:
        ZakoAI_Type45_AddHitSphere_8013D98C(obj);

        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].end) {
            obj->loopSE = Sound_AddLoopEntry_8008850C(0x707C, 0x1000, &obj->posX);
            obj->state = 3;
            obj->anim = 2;
            obj->animFrame = ((Entry *)obj->animTable)[2].start;
        }
        break;
    case 3:
        Zako_FollowPath_800585F0(obj, 0x28, 0, 1);

        if (obj->pathIdx == 0) {
            obj->state = 4;
            obj->velY = 0;
            obj->turnLeft = 0;
            Obj_Countdown_800558AC(obj, 0x14);
        } else {
            Obj_ApplyVelocity_80055510(obj);
        }

        ZakoAI_Type45_AddHitSphere_8013D98C(obj);
        break;
    case 4:
        obj->velY += 8;
        Obj_ApplyVelocity_80055510(obj);

        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            Sound_FreeLoopSlot_800881F8(obj->loopSE);
            D_800E7860_zakoGen.live--;
            Zako_Kill_80051EB8(obj, 0);
        }
        break;
    }
}
