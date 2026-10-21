#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 start;                          // first frame of the animation
    u16 end;                            // last frame of the animation
} Entry;

extern void ZakoAI_Type08_ClearBolts_801401F4();
extern void Zako_EmptyStub_80058154(Zako *, s32);
extern s32 ZakoAI_Type08_CheckHit_80140730(Zako *);
extern void ZakoAI_Type08_AimAtPlayer_80140694(Zako *);
extern s32 ZakoAI_Type08_PlayerNearHome_801406FC(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void ZakoAI_Type08_MuzzlePos_80140380(Zako *, void *, s32);
extern void ZakoAI_Type08_ChargeEffect_801403E8(Zako *);
extern void ZakoAI_Type08_Fire_80140598(Zako *);

void ZakoAI_Type08_Update_80140800(Zako *obj) {
    if (!((obj->flags.w >> 3) & 1)) {
        obj->shadowSize = 100;
        obj->turnSpeed = 0x5B;
        obj->radius = 0xC8;
        obj->height = 0xC8;
        obj->flags.w = (obj->flags.w & 0xFF3FFFFF) | 0x800000;
        obj->drops = 4;
        obj->flags.w &= ~0x1000;
        obj->size = 6;
        obj->flags.w = (obj->flags.w & 0xFCFFFFFF) | 0x2000000;
        ZakoAI_Type08_ClearBolts_801401F4();
        obj->state = 1;
        obj->anim = 0;
        obj->animFrame = ((Entry *)obj->animTable)[0].start;
        obj->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(obj, obj->radius);

    if (ZakoAI_Type08_CheckHit_80140730(obj) != 0) {
        return;
    }

    ZakoAI_Type08_AimAtPlayer_80140694(obj);

    switch (obj->state) {
    case 1:
        if (ZakoAI_Type08_PlayerNearHome_801406FC(obj) != 0) {
            obj->state = 2;
            obj->anim = 1;
            obj->animFrame = ((Entry *)obj->animTable)[1].start;
            Obj_PlaySE_80055424(obj, 0x5C);
        }
        break;
    case 2:
        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].end) {
            obj->state = 3;
            obj->anim = 2;
            obj->animFrame = ((Entry *)obj->animTable)[2].start;
            Obj_Countdown_800558AC(obj, 0x90);
        }
        break;
    case 3:
        ZakoAI_Type08_MuzzlePos_80140380(obj, &obj->velX, 0xA2);
        ZakoAI_Type08_ChargeEffect_801403E8(obj);

        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            ZakoAI_Type08_Fire_80140598(obj);
            obj->state = 4;
            Obj_Countdown_800558AC(obj, 0x1E);
        }
        break;
    case 4:
        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            if (ZakoAI_Type08_PlayerNearHome_801406FC(obj) != 0) {
                obj->state = 3;
                Obj_Countdown_800558AC(obj, 0x90);
            } else {
                obj->state = 5;
                obj->anim = 3;
                obj->animFrame = ((Entry *)obj->animTable)[3].start;
                Obj_PlaySE_80055424(obj, 0x5C);
            }
        }
        break;
    case 5:
        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].end) {
            obj->state = 1;
            obj->anim = 0;
            obj->animFrame = ((Entry *)obj->animTable)[0].start;
        }
        break;
    }
}
