#include "ctx.h"
#include "zako.h"
#include "game.h"
#include "roomobj.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct Point {
    u16 x;
    u16 y;
    u16 z;
    u16 pad;
} Point;

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern Game D_800EC410_game;
extern u16 D_800AE9D0_rand1;

extern void ZakoAI_Type3C_Init_8013E930(Zako *);
extern void func_80058154(Zako *, s16);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern s32 ZakoAI_Type3C_PlayerInArea_8013E888(Zako *);
extern void ZakoAI_Type3C_StepSE_8013E654(Zako *, s32, s32);
extern s16 ZakoAI_Type3C_MoveSpeed_8013E308(Zako *);
extern s32 Zako_FollowPath_800585F0(Zako *, s32, s32, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern void ZakoAI_Type3C_Approach_8013E814(Zako *);
extern void ZakoAI_Type3C_CheckHit_8013E1F4(Zako *, s32);
extern void ZakoAI_Type3C_Attack_8013E6A4(Zako *);
extern void ZakoAI_Type3C_EndAttack_8013E7A8(Zako *);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s16, s16, s16, s32, s32);
extern void Zako_EnableCollision_80051DEC(Zako *);
extern void ZakoAI_Type3C_StartAttack_8013E4C4(Zako *, s32);
extern void TrickCastle_AddFx_8013D54C(s32, s32, Vec3s *, Vec3s *, s32);
extern void ZakoAI_Type3C_StartBreakApart_8013E17C(Zako *);
extern void ZakoAI_Type3C_UpdatePieces_8013DF2C(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void ZakoAI_Type3C_SignalDefeat_8013E134(Zako *);
extern void ZakoAI_Type3C_ResumeIfPlayerNear_8013E8EC(Zako *);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);

void ZakoAI_Type3C_Update_8013EA4C(Zako *arg0) {
    Vec3s v;
    Vec3s w;

    if (((arg0->flags.w >> 3) & 1) == 0) {
        ZakoAI_Type3C_Init_8013E930(arg0);
        arg0->flags.w |= 8;
    }
    func_80058154(arg0, arg0->radius);
    if (arg0->kbMode != 0) {
        return;
    }
    if ((arg0->flags.w >> 20) & 1) {
        arg0->flags.w &= ~0x100000;
        if (arg0->life == 0) {
            arg0->state = 6;
            arg0->anim = 14;
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
            Obj_PlaySE_80055424(arg0, 0x3B);
        }
    }
    switch (arg0->state) {
    case 1:
        if (D_800EC410_game.room == 0x32 && D_800EC410_game.spawnEntries[6].unk14 != 0) {
            Zako_Kill_80051EB8(arg0, 0);
        } else if (ZakoAI_Type3C_PlayerInArea_8013E888(arg0) != 0) {
            arg0->state = 2;
            arg0->anim = 4;
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
        }
        break;
    case 2:
        ZakoAI_Type3C_StepSE_8013E654(arg0, 0x20, -1);
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            arg0->state = 10;
            arg0->anim = 0;
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
        }
        break;
    case 10:
        if (Zako_FollowPath_800585F0(arg0, ZakoAI_Type3C_MoveSpeed_8013E308(arg0), 0, 1) != 0) {
            arg0->state = 3;
        }
        Obj_ApplyVelocity_80055510(arg0);
        ZakoAI_Type3C_StepSE_8013E654(arg0, 0, 0x12);
        break;
    case 3:
        if (ZakoAI_Type3C_PlayerInArea_8013E888(arg0) == 0) {
            arg0->state = 7;
            arg0->pathIdx = 0;
            arg0->flags.w |= 0x40;
        } else {
            ZakoAI_Type3C_Approach_8013E814(arg0);
        }
        ZakoAI_Type3C_CheckHit_8013E1F4(arg0, 0);
        break;
    case 4:
        ZakoAI_Type3C_Attack_8013E6A4(arg0);
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            ZakoAI_Type3C_EndAttack_8013E7A8(arg0);
        }
        break;
    case 12:
        ZakoAI_Type3C_CheckHit_8013E1F4(arg0, 1);
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            switch (arg0->anim) {
            case 12:
                goto reset;
            case 13:
                arg0->anim = 12;
                arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
                break;
            }
        }
        break;
    case 11:
        if (arg0->animFrame < ((Entry *)arg0->animTable)[arg0->anim].unk0 + 3 && arg0->anim == 8 && !(arg0->flags.w & 1)) {
            if (Zako_PopHitResult_8005830C(arg0, 0) == 6) {
                arg0->flags.w |= 1;
            } else {
                arg0->hit[0] = Zako_AddHitSphereNear_80058240(arg0, 0x1F4, arg0->posX, arg0->posY, arg0->posZ, 0, 0x100);
            }
        }
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            Zako_EnableCollision_80051DEC(arg0);
            if (arg0->anim == 8) {
                arg0->anim = 9;
                arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
            } else if (arg0->anim == 9) {
                arg0->anim = 10;
                arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
            } else if (arg0->flags.w & 1) {
                ZakoAI_Type3C_StartAttack_8013E4C4(arg0, 2);
            } else {
                goto reset;
            }
        }
        break;
    case 5:
    reset:
        arg0->state = 3;
        arg0->anim = 0;
        arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
        break;
    case 6:
        if (arg0->anim == 14) {
            if (!(D_800EC410_game.frame & 1)) {
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                v.x = arg0->posX + ((D_800AE9D0_rand1 >> 8) - 0x80);
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                v.y = arg0->posY - (D_800AE9D0_rand1 >> 8);
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                v.z = arg0->posZ + ((D_800AE9D0_rand1 >> 8) - 0x80);
                w.x = 0;
                w.y = -0x46;
                w.z = 0;
                TrickCastle_AddFx_8013D54C(1, arg0->slot, &v, &w, 0);
            }
            if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
                arg0->anim = 5;
                arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
            }
        } else if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2 - 13) {
            ZakoAI_Type3C_StartBreakApart_8013E17C(arg0);
        }
        break;
    case 13:
        ZakoAI_Type3C_UpdatePieces_8013DF2C(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            ZakoAI_Type3C_SignalDefeat_8013E134(arg0);
            Zako_Kill_80051EB8(arg0, 1);
        }
        break;
    case 7:
        ZakoAI_Type3C_ResumeIfPlayerNear_8013E8EC(arg0);
        if (Zako_FollowPath_800585F0(arg0, ZakoAI_Type3C_MoveSpeed_8013E308(arg0), 0, 1) != 0) {
            arg0->state = 8;
            Obj_TurnToward_8005687C(arg0, ((Point *)arg0->path)[1].x - arg0->posX, ((Point *)arg0->path)[1].z - arg0->posZ, 0, arg0->turnSpeed);
        }
        Obj_ApplyVelocity_80055510(arg0);
        ZakoAI_Type3C_StepSE_8013E654(arg0, 0, 0x12);
        ZakoAI_Type3C_CheckHit_8013E1F4(arg0, 0);
        break;
    case 8:
        ZakoAI_Type3C_ResumeIfPlayerNear_8013E8EC(arg0);
        ZakoAI_Type3C_CheckHit_8013E1F4(arg0, 0);
        if (arg0->turnLeft == 0) {
            arg0->state = 9;
            arg0->anim = 4;
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk2 - 2;
        }
        break;
    case 9:
        arg0->animFrame -= 2;
        if (arg0->animFrame <= ((Entry *)arg0->animTable)[arg0->anim].unk0) {
            arg0->anim = 3;
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
            arg0->state = 1;
        }
        break;
    }
}
