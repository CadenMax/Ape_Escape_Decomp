#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 start;                          // animTable entry: first frame
    u16 end;                            // animTable entry: last frame
} Entry;

extern void Zako_DisableCollision_80051E54(Zako *);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern void ZakoAI_Type6F_ResetWhenAway_8013E1B4(Zako *);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void ZakoAI_Type6F_SpawnEffect2B_8013DEEC(Zako *, s32);
extern void Zako_EnableCollision_80051DEC(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void ZakoAI_Type6F_CirclePlayer_8013E05C(Zako *);
extern s32 ZakoAI_Type6F_CheckHit_8013DFEC(Zako *);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s16, s16, s16, s32, s32);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern void Zako_DropItems_8005218C(Zako *);

void ZakoAI_Type6F_UpdatePlaced_8013E214(Zako *a) {
    if (((a->flags.w >> 3) & 1) == 0) {
        a->shadowSize = 0x32;
        a->turnSpeed = 0x2D;
        a->radius = 0x78;
        a->height = 0x96;
        a->size = 0;
        a->countdown = 0;
        a->drops = 1;
        a->flags.w &= ~0x1000;
        a->flags.w &= ~1;
        Zako_DisableCollision_80051E54(a);
        a->anim = 2;
        a->state = 1;
        a->animFrame = ((Entry *)a->animTable)[2].start;
        a->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(a, a->radius);
    ZakoAI_Type6F_ResetWhenAway_8013E1B4(a);

    switch (a->state) {
    case 1:
        Zako_TurnToPlayer_8005698C(a);

        if (!(a->flags.w & 1)) {
            if (Zako_IsPlayerOutOfRange_8005656C(a, a->homeX, a->posY, a->homeZ, a->searchRadius) == 0) {
                a->state = 2;
                Obj_Countdown_800558AC(a, 0x28);
                a->flags.w |= 1;
            }
        }
        break;
    case 2:
        Zako_TurnToPlayer_8005698C(a);
        ZakoAI_Type6F_SpawnEffect2B_8013DEEC(a, 1);

        if (a->countdown != 0) {
            if (--a->countdown == 1) {
                a->state = 3;
                Obj_Countdown_800558AC(a, 8);
            }
        }
        break;
    case 3:
        Zako_TurnToPlayer_8005698C(a);
        ZakoAI_Type6F_SpawnEffect2B_8013DEEC(a, 2);
        a->size = (8 - a->countdown) / 2;

        if (Obj_Countdown_800558AC(a, -1) == 0) {
            a->state = 4;
            a->size = 4;
            Zako_EnableCollision_80051DEC(a);
            a->unkA8 = 0;
            a->orbitAngle = 0;
            a->flags.w |= 0x10000;
            Obj_PlaySE_80055424(a, 0xB5);
            Obj_Countdown_800558AC(a, 0xF0);
        }
        break;
    case 4:
        ZakoAI_Type6F_CirclePlayer_8013E05C(a);
        ZakoAI_Type6F_SpawnEffect2B_8013DEEC(a, 2);

        if (ZakoAI_Type6F_CheckHit_8013DFEC(a) == 0) {
            a->hit[0] = Zako_AddHitSphereNear_80058240(a, 0xAA, a->posX, a->posY, a->posZ, 1, 0x201);

            if (Obj_Countdown_800558AC(a, -1) == 0) {
                a->state = 1;
                Obj_Countdown_800558AC(a, 0x28);
                a->size = 0;
                a->posX = a->homeX;
                a->posY = a->homeY;
                a->posZ = a->homeZ;
                Zako_DisableCollision_80051E54(a);
            }
        }
        break;
    case 5:
        break;
    case 6:
        ZakoAI_Type6F_SpawnEffect2B_8013DEEC(a, 2);

        if (a->animFrame >= ((Entry *)a->animTable)[a->anim].end) {
            Zako_Kill_80051EB8(a, 1);
            Zako_DropItems_8005218C(a);
        }
        break;
    }
}
