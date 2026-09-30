#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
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

void ZakoAI_Type4A_Update_8013D368(Zako *arg0) {
    if (((arg0->flags.w >> 3) & 1) == 0) {
        arg0->shadowSize = 0x32;
        arg0->turnSpeed = 0x5B;
        arg0->radius = 0x78;
        arg0->viewRadius = 0x118;
        arg0->hitAnim = 2;
        arg0->life = 0xC;
        arg0->drops = 0xA;
        arg0->unkA8 = 0;
        arg0->size = 0;
        arg0->attack = 1;
        arg0->collFlags = -0x7DFD;
        arg0->state = 1;
        arg0->anim = 0;
        arg0->animFrame = ((Entry *)arg0->animTable)[0].unk0;
        Zako_DisableCollision_80051E54(arg0);
        Zako_WarpToPathPoint_80058658(arg0, 0);
        Zako_FacePathPoint_8005868C(arg0, 1);
        arg0->pathIdx = 1;
        arg0->flags.w &= ~0x40;
        arg0->unk8F = 0;
        arg0->flags.w |= 8;
    }
    func_80058154(arg0, arg0->radius);
    switch (arg0->state) {
    case 1:
        if (Player_WithinXZ_80057114(arg0->homeX, arg0->homeZ, arg0->searchRadius) != 0) {
            arg0->state = 2;
            arg0->size = 6;
            arg0->unk8F = 0;
            Zako_EnableCollision_80051DEC(arg0);
        }
        break;
    case 2:
        if (Zako_FollowPath_800585F0(arg0, 0x28, 0, 0) != 0) {
            arg0->turnLeft = 0;
            ZakoAI_Type4A_AimHeading_8013D2B0(arg0);
            arg0->state = 3;
        } else {
            Zako_WalkSnap_80055480(arg0);
        }
        break;
    case 3:
        if (arg0->animFrame == ((Entry *)arg0->animTable)[arg0->anim].unk0) {
            Obj_PlaySE_80055424(arg0, D_8013F7F4_type4AChargeSe[((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 1]);
        }
        Zako_SetForwardVel_80056220(arg0, 0x28);
        Zako_WalkSnap_80055480(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0 && Zako_IsOutsideArea_80055390(arg0, -0x1F4) != 0) {
            arg0->state = 4;
            arg0->anim = 1;
            arg0->animFrame = ((Entry *)arg0->animTable)[1].unk0;
            Obj_PlaySE_80055424(arg0, 0x98);
            arg0->unkA8 = 0x140;
        }
        break;
    case 4:
        if (arg0->unkA8 != 0) {
            arg0->unkA8 -= 10;
            if (arg0->unkA8 < 0) {
                arg0->unkA8 = 0;
            }
            Zako_SetForwardVel_80056220(arg0, arg0->unkA8 >> 3);
            Zako_WalkOnGround_80056364(arg0, 0x64);
        }
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            arg0->state = 3;
            arg0->anim = 0;
            arg0->animFrame = ((Entry *)arg0->animTable)[0].unk0;
            ZakoAI_Type4A_AimHeading_8013D2B0(arg0);
            arg0->dir.vx = func_8002FC40(arg0->heading);
            arg0->dir.vz = func_8002FB70(arg0->heading);
            Obj_Countdown_800558AC(arg0, 0x1E);
        }
        break;
    }
    if (arg0->state != 1) {
        Zako_SpawnEffect_80057524(arg0, 5, -((arg0->dir.vx * 25) >> 9), 0, -((arg0->dir.vz * 25) >> 9));
        if (Zako_PopHitResult_8005830C(arg0, 0) == 6) {
            Zako_DisableCollision_80051E54(arg0);
            arg0->unk8F = 0x3C;
        }
        if (arg0->unk8F != 0) {
            if (--arg0->unk8F == 0) {
                Zako_EnableCollision_80051DEC(arg0);
            }
        } else if (((arg0->flags.w >> 2) & 1) == 0) {
            arg0->hit[0] = Zako_AddHitSphereNear_80058240(arg0, arg0->radius + 0x32, arg0->rootTrans[0], arg0->rootTrans[1], arg0->rootTrans[2], arg0->attack, arg0->collFlags);
        }
    }
}
