#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 start;                          // Zako.animTable entry: first frame
    u16 unk2;
} Entry;

extern ZakoGen D_800E7860_zakoGen;
extern u8 D_80140AC8_type23Chunks[];

extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern s32 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern s32 Zako_IsSpikeInBoxXYZ_80057014(Zako *, s32);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s16, s16, s16, s32, s32);
extern void memset(void *, s32, s32);
extern void Effect_SpawnChunks_80070310(SVECTOR *, void *);
extern void Zako_Kill_80051EB8(Zako *, s32);

// A falling hazard: its shadow grows for 50 frames, then it drops to the ground and breaks into chunks. On breaking it decrements the generator's live count (D_800E7860_zakoGen.live).
void ZakoAI_Type23_Update_8013ED00(Zako *obj) {
    SVECTOR b;
    SVECTOR a;
    s16 y;

    if (!((obj->flags.w >> 3) & 1)) {
        obj->velY = 0x96;
        obj->radius = 1;
        obj->collFlags = -0x7DFD;
        obj->attack = 1;
        obj->shadowSize = 0;
        obj->velZ = 0;
        obj->velX = 0;
        obj->unk8F = 0;
        obj->flags.w &= ~0x1000;
        obj->homeY = obj->posY;
        Obj_Countdown_800558AC(obj, 0x32);
        obj->anim = 0;
        obj->animFrame = ((Entry *)obj->animTable)[0].start;
        obj->flags.w |= 8;
    }

    switch (obj->state) {
    case 1:
        obj->size = 0;
        obj->shadowSize += 6;

        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            obj->size = 10;
            obj->state = 2;
        }
        break;
    case 2:
        obj->velY += 6;
        obj->posY += obj->velY;
        y = Zako_GetGroundY_80056C78(obj, 0, 0, 0);
        if (y < obj->posY) {
            obj->posY = y;
            obj->state = 3;
            obj->unk8F++;
        }

        if (Zako_IsSpikeInBoxXYZ_80057014(obj, 0x1F4) != 0) {
            Zako_AddHitSphereNear_80058240(obj, 0x190, obj->posX, obj->posY + 0x64, obj->posZ, 0xA01, 0x203);
        } else if (obj->posY < y - 0x2BC) {
            Zako_AddHitSphereNear_80058240(obj, 0x190, obj->posX, obj->posY, obj->posZ, 1, 0x101);
        }
        break;
    case 3:
        memset(&a, 0, 8);
        a.vx = obj->posX;
        a.vy = obj->posY;
        a.vz = obj->posZ;
        b = a;
        Effect_SpawnChunks_80070310(&b, D_80140AC8_type23Chunks);
        Zako_Kill_80051EB8(obj, 0);
        D_800E7860_zakoGen.live--;
        break;
    }
}
