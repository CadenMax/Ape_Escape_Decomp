#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
} Entry;

extern u16 D_800AE9D0_rand1;
extern s32 D_8013F7F4_type4AChargeSe[];

extern void Zako_DisableCollision_80051E54(Zako *);
extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern void func_80058154(Zako *, s32);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void Zako_EnableCollision_80051DEC(Zako *);
extern s32 Zako_FollowPath_800585F0(Zako *, s32, s32, s32);
extern void ZakoAI_Type4A_AimHeading_8013D2B0(Zako *);
extern void Zako_WalkSnap_80055480(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_SetForwardVel_80056220(Zako *, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern s32 Zako_IsOutsideArea_80055390(Zako *, s32);
extern void Zako_WalkOnGround_80056364(Zako *, s32);
extern s16 func_8002FC40(s32);
extern s16 func_8002FB70(s32);
extern void Zako_SpawnEffect_80057524(Zako *, s32, s32, s32, s32);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s16, s32, s32, s32, s32, s32);

void ZakoAI_Type4A_Update_8013D368(Zako *z) {
    if (((z->flags.w >> 3) & 1) == 0) {
        z->shadowSize = 0x32;
        z->turnSpeed = 0x5B;
        z->radius = 0x78;
        z->viewRadius = 0x118;
        z->hitAnim = 2;
        z->life = 0xC;
        z->drops = 0xA;
        z->unkA8 = 0;
        z->size = 0;
        z->attack = 1;
        z->collFlags = -0x7DFD;
        z->state = 1;
        z->anim = 0;
        z->animFrame = ((Entry *)z->animTable)[0].start;
        Zako_DisableCollision_80051E54(z);
        Zako_WarpToPathPoint_80058658(z, 0);
        Zako_FacePathPoint_8005868C(z, 1);
        z->pathIdx = 1;
        z->flags.w &= ~0x40;
        z->unk8F = 0;
        z->flags.w |= 8;
    }
    func_80058154(z, z->radius);
    switch (z->state) {
    case 1:
        if (Player_WithinXZ_80057114(z->homeX, z->homeZ, z->searchRadius) != 0) {
            z->state = 2;
            z->size = 6;
            z->unk8F = 0;
            Zako_EnableCollision_80051DEC(z);
        }
        break;
    case 2:
        if (Zako_FollowPath_800585F0(z, 0x28, 0, 0) != 0) {
            z->turnLeft = 0;
            ZakoAI_Type4A_AimHeading_8013D2B0(z);
            z->state = 3;
        } else {
            Zako_WalkSnap_80055480(z);
        }
        break;
    case 3:
        if (z->animFrame == ((Entry *)z->animTable)[z->anim].start) {
            Obj_PlaySE_80055424(z, D_8013F7F4_type4AChargeSe[((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 1]);
        }
        Zako_SetForwardVel_80056220(z, 0x28);
        Zako_WalkSnap_80055480(z);
        if (Obj_Countdown_800558AC(z, -1) == 0 && Zako_IsOutsideArea_80055390(z, -0x1F4) != 0) {
            z->state = 4;
            z->anim = 1;
            z->animFrame = ((Entry *)z->animTable)[1].start;
            Obj_PlaySE_80055424(z, 0x98);
            z->unkA8 = 0x140;
        }
        break;
    case 4:
        if (z->unkA8 != 0) {
            z->unkA8 -= 10;
            if (z->unkA8 < 0) {
                z->unkA8 = 0;
            }
            Zako_SetForwardVel_80056220(z, z->unkA8 >> 3);
            Zako_WalkOnGround_80056364(z, 0x64);
        }
        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            z->state = 3;
            z->anim = 0;
            z->animFrame = ((Entry *)z->animTable)[0].start;
            ZakoAI_Type4A_AimHeading_8013D2B0(z);
            z->dir.vx = func_8002FC40(z->heading);
            z->dir.vz = func_8002FB70(z->heading);
            Obj_Countdown_800558AC(z, 0x1E);
        }
        break;
    }
    if (z->state != 1) {
        Zako_SpawnEffect_80057524(z, 5, -((z->dir.vx * 25) >> 9), 0, -((z->dir.vz * 25) >> 9));
        if (Zako_PopHitResult_8005830C(z, 0) == 6) {
            Zako_DisableCollision_80051E54(z);
            z->unk8F = 0x3C;
        }
        if (z->unk8F != 0) {
            if (--z->unk8F == 0) {
                Zako_EnableCollision_80051DEC(z);
            }
        } else if (((z->flags.w >> 2) & 1) == 0) {
            z->hit[0] = Zako_AddHitSphereNear_80058240(z, z->radius + 0x32, z->rootTrans[0], z->rootTrans[1], z->rootTrans[2], z->attack, z->collFlags);
        }
    }
}
