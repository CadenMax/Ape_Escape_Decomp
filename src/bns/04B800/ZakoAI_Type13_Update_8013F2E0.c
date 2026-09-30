#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

extern Player D_800EC2A0_player;

extern void Zako_InitOrbit_80055F3C(Zako *, s32);
extern void func_80058154(Zako *, s16);
extern void ZakoAI_Type13_EndKnockback_8013F26C(Zako *);
extern void Zako_OrbitHome_80055E8C(Zako *, s32);
extern void Zako_ReturnToHomeY_80055BBC(Zako *, s32);
extern void Zako_MoveAboveGround_80056400(Zako *, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern s32 Zako_SeesPlayer_800567D8(Zako *, s32, s32, s32);
extern void ZakoAI_Type13_StartAttack_8013EFF8(Zako *);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern void ZakoAI_Type13_StartDive_8013F21C(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void ZakoAI_Type13_Dive_8013F0F8(Zako *);
extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern void ZakoAI_Type13_StartReturn_8013EF6C(Zako *);
extern void ZakoAI_Type13_ReturnHome_8013F030(Zako *);
extern void Zako_PlayCycleSE_80054240(Zako *);

void ZakoAI_Type13_Update_8013F2E0(Zako *arg0) {
    s16 temp;

    if (((arg0->flags.w >> 3) & 1) == 0) {
        arg0->shadowSize = 0x32;
        arg0->turnSpeed = 0x5B;
        arg0->radius = 0x3C;
        arg0->attack = 0x201;
        arg0->collFlags = -0x7EFD;
        arg0->viewRadius = 0x64;
        arg0->hitAnim = 1;
        arg0->life = 6;
        arg0->drops = 8;
        temp = arg0->homeY - 0xC8;
        arg0->homeY = temp;
        arg0->posY = temp;
        arg0->anim = 0;
        arg0->flags.w |= 0x200000;
        arg0->animFrame = ((Entry *)arg0->animTable)->unk0;
        Zako_InitOrbit_80055F3C(arg0, 8);
        arg0->flags.w |= 8;
    }
    func_80058154(arg0, arg0->radius);
    if (arg0->kbMode != 0) {
        arg0->flags.w &= ~0xC00000;
        ZakoAI_Type13_EndKnockback_8013F26C(arg0);
        return;
    }
    switch (arg0->state) {
    case 1:
        Zako_OrbitHome_80055E8C(arg0, 8);
        Zako_ReturnToHomeY_80055BBC(arg0, 8);
        Zako_MoveAboveGround_80056400(arg0, 0x14);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            if (Zako_SeesPlayer_800567D8(arg0, 0x168, -0x1000, 0x400) != 0) {
                ZakoAI_Type13_StartAttack_8013EFF8(arg0);
            }
        }
        break;
    case 2:
        Obj_TurnToward_8005687C(arg0, D_800EC2A0_player.posX - (u16)arg0->posX, D_800EC2A0_player.posZ - (u16)arg0->posZ, 0, 0x1000);
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2 - 0xA) {
            ZakoAI_Type13_StartDive_8013F21C(arg0);
        }
        break;
    case 3:
        if (arg0->unk8F < 3) {
            arg0->unk8F++;
            if (arg0->unk8F == 3) {
                Obj_PlaySE_80055424(arg0, 0xA6);
            }
        }
        ZakoAI_Type13_Dive_8013F0F8(arg0);
        if (Zako_GetGroundY_80056C78(arg0, 0, 0, 0) < arg0->posY) {
            ZakoAI_Type13_StartReturn_8013EF6C(arg0);
        } else if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            if (arg0->anim != 4) {
                arg0->anim = 4;
                arg0->animFrame = ((Entry *)arg0->animTable)[4].unk0;
            }
        }
        break;
    case 4:
        ZakoAI_Type13_ReturnHome_8013F030(arg0);
        break;
    case 5:
        Obj_TurnToward_8005687C(arg0, D_800EC2A0_player.posX - (u16)arg0->posX, D_800EC2A0_player.posZ - (u16)arg0->posZ, 0, 0x1000);
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            if (++arg0->unk8F == 3) {
                if (Zako_SeesPlayer_800567D8(arg0, 0x168, -0x1000, 0x400) != 0) {
                    ZakoAI_Type13_StartAttack_8013EFF8(arg0);
                } else {
                    arg0->state = 1;
                    arg0->countdown = 0;
                }
            }
        }
        break;
    }
    Zako_PlayCycleSE_80054240(arg0);
}
