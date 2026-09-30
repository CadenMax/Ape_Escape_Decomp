#include "ctx.h"
#include "zako.h"

extern s32 func_8013D1CC(void);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern void func_8013D000(Zako *);
extern void func_80058154(Zako *, s16);
extern void func_8013D2DC(Zako *);
extern void func_8013D378(Zako *);
extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s16, s32, s16, s16);
extern void Zako_ChasePlayer_80055C20(Zako *, s32);
extern void Zako_Wander_80055DE0(Zako *, s32, s32);
extern void Zako_WalkSnap_80055480(Zako *);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void func_8013D33C(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s16, s16, s16, s16, s16, s16);
extern void Zako_RunFromPlayer_80056148(Zako *, s32);
extern s32 Zako_UpdateLeap_800572EC(Zako *);
extern void func_8013D3D8(Zako *);

void func_8013D484(Zako *entity) {
    if (((entity->flags.w >> 3) & 1) == 0) {
        if (func_8013D1CC() != 0) {
            Zako_Kill_80051EB8(entity, 0);
            return;
        }
        func_8013D000(entity);
        entity->flags.w |= 8;
    }

    func_80058154(entity, entity->unk44);

    if (((entity->flags.w >> 20) & 1) != 0) {
        func_8013D2DC(entity);
        entity->flags.w &= 0xFFEFFFFF;
    }

    func_8013D378(entity);

    switch (entity->state) {
    case 1:
        if (Zako_IsPlayerOutOfRange_8005656C(entity, entity->homeX, entity->posY, entity->homeZ, entity->unkA4) == 0) {
            Zako_ChasePlayer_80055C20(entity, 0xE);
        } else {
            Zako_Wander_80055DE0(entity, 0xE, 0);
        }
        Zako_WalkSnap_80055480(entity);
        if (Zako_PopHitResult_8005830C(entity, 0) == 6) {
            if (entity->type == 0x69) {
                func_8013D33C(entity);
            } else {
                entity->state = 3;
                Obj_Countdown_800558AC(entity, 0x3C);
            }
        } else {
            entity->hit[0] = Zako_AddHitSphereNear_80058240(entity, entity->unk44 + 0x32, entity->posX,
                                          entity->posY - (entity->viewRadius >> 1), entity->posZ,
                                          entity->unk48, entity->unk4A);
        }
        break;
    case 3:
        Zako_RunFromPlayer_80056148(entity, 0xE);
        Zako_WalkSnap_80055480(entity);
        if (Obj_Countdown_800558AC(entity, -1) == 0) {
            entity->state = 1;
        }
        break;
    case 2:
        if (Zako_UpdateLeap_800572EC(entity) != 0) {
            entity->velZ = 0;
            entity->velY = 0;
            entity->velX = 0;
            entity->state = 1;
            entity->anim = 0;
            entity->animFrame = *entity->animTable;
        }
        break;
    }

    func_8013D3D8(entity);
}
