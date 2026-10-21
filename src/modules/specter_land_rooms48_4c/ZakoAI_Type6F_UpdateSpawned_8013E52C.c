#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 start;                          // animTable entry: first frame
    u16 end;                            // animTable entry: last frame
} Entry;

extern Zako D_800E6A20_zako[];

extern void Obj_PlaySE_80055424(Zako *, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern void ZakoAI_Type6F_SpawnEffect2B_8013DEEC(Zako *, s32);
extern void ZakoAI_Type6F_CirclePlayer_8013E05C(Zako *);
extern s32 ZakoAI_Type6F_CheckHit_8013DFEC(Zako *);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s16, s16, s16, s32, s32);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern void Zako_DropItems_8005218C(Zako *);

void ZakoAI_Type6F_UpdateSpawned_8013E52C(Zako *a) {
    if (((a->flags.w >> 3) & 1) == 0) {
        a->shadowSize = 0x32;
        a->turnSpeed = 0x2D;
        a->radius = 0x78;
        a->height = 0x96;
        a->size = 0;
        a->countdown = 0;
        a->drops = 1;
        a->flags.w &= ~0x1000;
        a->size = 4;
        a->flags.w |= 0x10000;
        a->unkA8 = 0;
        a->orbitAngle = 0;
        a->dir = D_800E6A20_zako[a->parent].dir;
        a->heading = D_800E6A20_zako[a->parent].heading;
        Obj_PlaySE_80055424(a, 0xB5);
        Obj_Countdown_800558AC(a, 0x14);
        a->anim = 2;
        a->state = 1;
        a->animFrame = ((Entry *)a->animTable)[2].start;
        a->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(a, a->radius);

    switch (a->state) {
    case 1:
        ZakoAI_Type6F_SpawnEffect2B_8013DEEC(a, 2);

        if (Obj_Countdown_800558AC(a, -1) == 0) {
            a->state = 4;
            Obj_Countdown_800558AC(a, 0xF0);
        }
        break;
    case 4:
        ZakoAI_Type6F_CirclePlayer_8013E05C(a);
        ZakoAI_Type6F_SpawnEffect2B_8013DEEC(a, 2);

        if (ZakoAI_Type6F_CheckHit_8013DFEC(a) == 0) {
            a->hit[0] = Zako_AddHitSphereNear_80058240(a, 0xAA, a->posX, a->posY, a->posZ, 1, 0x201);

            if (Obj_Countdown_800558AC(a, -1) == 0) {
                Zako_Kill_80051EB8(a, 0);
            }
        }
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
