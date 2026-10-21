#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
} Entry;

extern ZakoGen D_800E7860_zakoGen;

extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern void ZakoAI_Type40_InitDebris_8013D804(void);
extern void Zako_EmptyStub_80058154(Zako *, s32);
extern s8 Sound_AddLoopEntry_8008850C(s32, s32, s32 *);
extern void Zako_FollowPath_800585F0(Zako *, s32, s32, s32);
extern s16 Zako_IsNearPathPoint_8005848C(Zako *, s32 *, s32, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s16, s16, s16, s32, s32);
extern void ZakoAI_Type40_BurstDebris_8013D89C(Zako *);
extern void Sound_FreeLoopSlot_800881F8(s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_Kill_80051EB8(Zako *, s32);

// Follows its patrol path with a hit sphere (loop SE 0x707C from path point 2), then within 0x64 of the last point spawns debris (BurstDebris), plays SE 0xBD and dies; it decrements D_800E7860_zakoGen.live, the generator's live count.
void ZakoAI_Type40_Update_8013DD40(Zako *obj) {
    if (!((obj->flags.w >> 3) & 1)) {
        obj->turnSpeed = 0x5B;
        obj->shadowSize = 0x190;
        obj->height = 0x320;
        obj->radius = 1;
        obj->collFlags = -0x7EFD;
        obj->attack = 1;
        obj->velZ = 0;
        obj->velY = 0;
        obj->velX = 0;
        obj->unk8F = 0;
        obj->orbitAngle = 0;
        obj->flags.w &= ~0x1000;
        obj->pathIdx = 1;
        obj->flags.w &= ~0x40;
        Zako_WarpToPathPoint_80058658(obj, 0);
        Zako_FacePathPoint_8005868C(obj, 2);
        ZakoAI_Type40_InitDebris_8013D804();
        obj->anim = 0;
        obj->animFrame = ((Entry *)obj->animTable)[0].start;
        obj->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(obj, obj->radius);

    switch (obj->state) {
    case 1:
        if (obj->pathIdx == 2) {
            obj->loopSE = Sound_AddLoopEntry_8008850C(0x707C, 0x1000, &obj->posX);
            obj->state = 2;
            obj->unk8F = 0x11;
        }
    case 2:
        if (obj->unk8F != 0) {
            obj->unk8F--;
        }

        Zako_FollowPath_800585F0(obj, obj->pathIdx == 1 ? 0x6E : 0x28, 0, 1);

        if (Zako_IsNearPathPoint_8005848C(obj, &obj->posX, 0x64, (u8)(obj->pathLen - 1)) != 0) {
            obj->state = 3;
            break;
        }

        Obj_ApplyVelocity_80055510(obj);
        Zako_AddHitSphereNear_80058240(obj, 0x190, (s16)obj->posX, (s16)(obj->posY - 0x190), (s16)obj->posZ, 0xA01, 0x200);
        obj->turnLeft = 0;
        break;
    case 3:
        ZakoAI_Type40_BurstDebris_8013D89C(obj);
        Sound_FreeLoopSlot_800881F8(obj->loopSE);
        Obj_PlaySE_80055424(obj, 0xBD);
        D_800E7860_zakoGen.live--;
        Zako_Kill_80051EB8(obj, 0);
        break;
    }
}
