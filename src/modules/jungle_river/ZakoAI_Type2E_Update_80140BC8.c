#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
} Entry;

extern ZakoGen D_800E7860_zakoGen;
extern u8 D_801426F8_type2EChunks[];

extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void Zako_EmptyStub_80058154(Zako *, s32);
extern s8 Sound_AddLoopEntry_8008850C(s32, s32, s32 *);
extern void Zako_FollowPath_800585F0(Zako *, s32, s32, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s16, s16, s16, s32, s32);
extern void ZakoAI_Type2E_SpawnTrail_80140A70(Zako *);
extern void memset(void *, s32, s32);
extern void Effect_SpawnChunks_80070310(SVECTOR *, void *);
extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void Sound_FreeLoopSlot_800881F8(s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_Kill_80051EB8(Zako *, s32);
// ZAKO type 0x2E (D_800AF430_zakoHandlers[0x2E]): runs along its path with a big hit sphere and a trail, and bursts at the end of the path.
void ZakoAI_Type2E_Update_80140BC8(Zako *obj) {
    SVECTOR b;
    SVECTOR a;
    s32 i;

    if (!((obj->flags.w >> 3) & 1)) {
        obj->shadowSize = 0x190;
        obj->turnSpeed = 0x5B;
        obj->height = 0x320;
        obj->radius = 1;
        obj->collFlags = -0x7EFD;
        obj->attack = 1;
        obj->velZ = 0;
        obj->velY = 0;
        obj->velX = 0;
        obj->orbitAngle = 0;
        obj->flags.w &= ~0x1000;
        obj->pathIdx = 1;
        obj->flags.w &= ~0x40;
        Zako_WarpToPathPoint_80058658(obj, 0);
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
        }
    case 2:
        Zako_FollowPath_800585F0(obj, 0x3C, 0, 1);

        if (obj->pathIdx >= 2 && obj->anim == 0 && obj->animFrame == ((Entry *)obj->animTable)[obj->anim].end) {
            obj->anim = 1;
            obj->animFrame = ((Entry *)obj->animTable)[1].start;
        }

        if (obj->pathIdx == 0) {
            obj->state = 3;
            break;
        }

        Obj_ApplyVelocity_80055510(obj);
        Zako_AddHitSphereNear_80058240(obj, 0x190, obj->posX, obj->posY - 0x190, obj->posZ, 0xA01, 0x200);

        if (!((obj->flags.w >> 2) & 1)) {
            ZakoAI_Type2E_SpawnTrail_80140A70(obj);
        }
        break;
    case 3:
        memset(&a, 0, 8);
        a.vx = obj->posX;
        a.vy = obj->posY;
        a.vz = obj->posZ;
        b = a;
        Effect_SpawnChunks_80070310(&b, D_801426F8_type2EChunks);
        b.vy -= 0x80;

        for (i = 0; i < 9; i++) {
            Effect_Spawn_80069918(6, &b);
        }

        Sound_FreeLoopSlot_800881F8(obj->loopSE);
        Obj_PlaySE_80055424(obj, 0x4D);
        D_800E7860_zakoGen.live--;
        Zako_Kill_80051EB8(obj, 0);
        break;
    }
}
