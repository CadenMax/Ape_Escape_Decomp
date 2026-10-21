#include "ctx.h"
#include "zako.h"
#include "game.h"
#include "roomobj.h"

typedef struct Entry {
    u16 start;                          // animTable entry start frame
    u16 end;                            // animTable entry end frame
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
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern s32 ZakoAI_Type3C_PlayerInArea_8013E888(Zako *);
extern void ZakoAI_Type3C_FrameSE_8013E654(Zako *, s32, s32);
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
extern void TrickCastle_AddEffect_8013D54C(s32, s32, Vec3s *, Vec3s *, s32);
extern void ZakoAI_Type3C_StartBreakApart_8013E17C(Zako *);
extern void ZakoAI_Type3C_UpdatePieces_8013DF2C(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void ZakoAI_Type3C_SignalDefeat_8013E134(Zako *);
extern void ZakoAI_Type3C_ResumeIfPlayerNear_8013E8EC(Zako *);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);

void ZakoAI_Type3C_Update_8013EA4C(Zako *z) {
    Vec3s pos;
    Vec3s vel;

    if (((z->flags.w >> 3) & 1) == 0) {
        ZakoAI_Type3C_Init_8013E930(z);
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);

    if (z->kbMode != 0) {
        return;
    }

    if ((z->flags.w >> 20) & 1) {
        z->flags.w &= ~0x100000;

        if (z->life == 0) {
            z->state = 6;
            z->anim = 14;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
            Obj_PlaySE_80055424(z, 0x3B);
        }
    }

    switch (z->state) {
    case 1:
        if (D_800EC410_game.room == 0x32 && D_800EC410_game.mechanisms[6].unk14 != 0) {
            Zako_Kill_80051EB8(z, 0);
        } else if (ZakoAI_Type3C_PlayerInArea_8013E888(z) != 0) {
            z->state = 2;
            z->anim = 4;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
        }
        break;
    case 2:
        ZakoAI_Type3C_FrameSE_8013E654(z, 0x20, -1);

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            z->state = 10;
            z->anim = 0;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
        }
        break;
    case 10:
        if (Zako_FollowPath_800585F0(z, ZakoAI_Type3C_MoveSpeed_8013E308(z), 0, 1) != 0) {
            z->state = 3;
        }

        Obj_ApplyVelocity_80055510(z);
        ZakoAI_Type3C_FrameSE_8013E654(z, 0, 0x12);
        break;
    case 3:
        if (ZakoAI_Type3C_PlayerInArea_8013E888(z) == 0) {
            z->state = 7;
            z->pathIdx = 0;
            z->flags.w |= 0x40;
        } else {
            ZakoAI_Type3C_Approach_8013E814(z);
        }

        ZakoAI_Type3C_CheckHit_8013E1F4(z, 0);
        break;
    case 4:
        ZakoAI_Type3C_Attack_8013E6A4(z);

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            ZakoAI_Type3C_EndAttack_8013E7A8(z);
        }
        break;
    case 12:
        ZakoAI_Type3C_CheckHit_8013E1F4(z, 1);

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            switch (z->anim) {
            case 12:
                z->state = 3;
                z->anim = 0;
                z->animFrame = ((Entry *)z->animTable)[z->anim].start;
                break;
            case 13:
                z->anim = 12;
                z->animFrame = ((Entry *)z->animTable)[z->anim].start;
                break;
            }
        }
        break;
    case 11:
        if (z->animFrame < ((Entry *)z->animTable)[z->anim].start + 3 && z->anim == 8 && !(z->flags.w & 1)) {
            if (Zako_PopHitResult_8005830C(z, 0) == 6) {
                z->flags.w |= 1;
            } else {
                z->hit[0] = Zako_AddHitSphereNear_80058240(z, 0x1F4, z->posX, z->posY, z->posZ, 0, 0x100);
            }
        }

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            Zako_EnableCollision_80051DEC(z);

            if (z->anim == 8) {
                z->anim = 9;
                z->animFrame = ((Entry *)z->animTable)[z->anim].start;
            } else if (z->anim == 9) {
                z->anim = 10;
                z->animFrame = ((Entry *)z->animTable)[z->anim].start;
            } else if (z->flags.w & 1) {
                ZakoAI_Type3C_StartAttack_8013E4C4(z, 2);
            } else {
                z->state = 3;
                z->anim = 0;
                z->animFrame = ((Entry *)z->animTable)[z->anim].start;
            }
        }
        break;
    case 5:
        z->state = 3;
        z->anim = 0;
        z->animFrame = ((Entry *)z->animTable)[z->anim].start;
        break;
    case 6:
        if (z->anim == 14) {
            if (!(D_800EC410_game.frame & 1)) {
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                pos.x = z->posX + ((D_800AE9D0_rand1 >> 8) - 0x80);
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                pos.y = z->posY - (D_800AE9D0_rand1 >> 8);
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                pos.z = z->posZ + ((D_800AE9D0_rand1 >> 8) - 0x80);
                vel.x = 0;
                vel.y = -0x46;
                vel.z = 0;
                TrickCastle_AddEffect_8013D54C(1, z->slot, &pos, &vel, 0);
            }

            if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
                z->anim = 5;
                z->animFrame = ((Entry *)z->animTable)[z->anim].start;
            }
        } else if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end - 13) {
            ZakoAI_Type3C_StartBreakApart_8013E17C(z);
        }
        break;
    case 13:
        ZakoAI_Type3C_UpdatePieces_8013DF2C(z);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            ZakoAI_Type3C_SignalDefeat_8013E134(z);
            Zako_Kill_80051EB8(z, 1);
        }
        break;
    case 7:
        ZakoAI_Type3C_ResumeIfPlayerNear_8013E8EC(z);

        if (Zako_FollowPath_800585F0(z, ZakoAI_Type3C_MoveSpeed_8013E308(z), 0, 1) != 0) {
            z->state = 8;
            Obj_TurnToward_8005687C(z, ((Point *)z->path)[1].x - z->posX, ((Point *)z->path)[1].z - z->posZ, 0, z->turnSpeed);
        }

        Obj_ApplyVelocity_80055510(z);
        ZakoAI_Type3C_FrameSE_8013E654(z, 0, 0x12);
        ZakoAI_Type3C_CheckHit_8013E1F4(z, 0);
        break;
    case 8:
        ZakoAI_Type3C_ResumeIfPlayerNear_8013E8EC(z);
        ZakoAI_Type3C_CheckHit_8013E1F4(z, 0);

        if (z->turnLeft == 0) {
            z->state = 9;
            z->anim = 4;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
            z->animFrame = ((Entry *)z->animTable)[z->anim].end - 2;
        }
        break;
    case 9:
        z->animFrame -= 2;
        if (z->animFrame <= ((Entry *)z->animTable)[z->anim].start) {
            z->anim = 3;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
            z->state = 1;
        }
        break;
    }
}
