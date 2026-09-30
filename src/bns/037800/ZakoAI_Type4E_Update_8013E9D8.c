#include "ctx.h"
#include "player.h"
#include "zako.h"
#include "game.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

extern Game D_800EC410_game;
extern Player D_800EC2A0_player;
extern s32 D_800EC2D8;
extern s32 D_80143168_type4EHitCooldown;
extern s32 D_80143164_type4EAttackSide;
extern s32 D_80143160_type4EPartHits;

extern void ZakoAI_Type4E_Init_8013E8A8(Zako *);
extern void func_80058154(Zako *, s16);
extern void Sound_FreeLoopSlot_800881F8(s32);
extern void Zako_ClampAnimFrame_800570F4(Zako *, s32);
extern void Zako_LoadModel_80052058(Zako *, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void ZakoAI_Type4E_Blow_8013E560(Zako *);
extern s32 ZakoAI_Type4E_CheckPartHit_8013E768(Zako *);
extern void ZakoAI_Type4E_EndFlinch_8013E848(Zako *);
extern void ZakoAI_Type4E_CheckHit_8013E688(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void ZakoAI_Type4E_EnterBlowState_8013E7EC(Zako *);

// ZAKO type 0x4E (D_800AF430_zakoHandlers[0x4E]): large enemy woken by a monkey signal (unkCF == 1); it blows Spike back (unkA8) and attacks with its two type-0x50 parts, flinching when a part is hit.
void ZakoAI_Type4E_Update_8013E9D8(Zako *arg0) {
    s32 d;

    if (((arg0->flags.w >> 3) & 1) == 0) {
        ZakoAI_Type4E_Init_8013E8A8(arg0);
        arg0->flags.w |= 8;
    }
    func_80058154(arg0, arg0->radius);
    if (D_80143168_type4EHitCooldown != 0) {
        D_80143168_type4EHitCooldown--;
    }
    if (arg0->unkA8 != 0) {
        arg0->unkA8 -= 10;
        if (D_800EC410_game.room == 9) {
            D_800EC2A0_player.moveX = -arg0->unkA8 / 2;
            D_800EC2A0_player.moveZ = -arg0->unkA8 / 2 - 10;
        } else {
            D_800EC2D8 = arg0->unkA8;
        }
        if (arg0->unkA8 == 0) {
            if (arg0->loopSE != -1) {
                Sound_FreeLoopSlot_800881F8(arg0->loopSE);
                arg0->loopSE = -1;
            }
        }
    }
    switch (arg0->state) {
    case 1:
        Zako_ClampAnimFrame_800570F4(arg0, ((Entry *)arg0->animTable)[arg0->anim].unk2);
        if (arg0->monkeySignal == 1) {
            arg0->state = 2;
            arg0->anim = 0;
            arg0->animFrame = ((Entry *)arg0->animTable)[0].unk0;
            Zako_LoadModel_80052058(arg0, 0x4E);
            arg0->monkeySignal = 0;
        }
        break;
    case 2:
        if (((Entry *)arg0->animTable)[arg0->anim].unk2 - 2 < arg0->animFrame) {
            arg0->state = 3;
            Obj_Countdown_800558AC(arg0, 10);
        }
        break;
    case 3:
        Zako_ClampAnimFrame_800570F4(arg0, ((Entry *)arg0->animTable)[arg0->anim].unk2);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            ZakoAI_Type4E_EnterBlowState_8013E7EC(arg0);
        }
        break;
    case 4:
        ZakoAI_Type4E_Blow_8013E560(arg0);
        if (ZakoAI_Type4E_CheckPartHit_8013E768(arg0) == 0 && Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->state = 8;
            arg0->anim = 5;
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
            D_80143164_type4EAttackSide = 0;
        }
        break;
    case 5:
        if ((arg0->anim == 2 || arg0->anim == 3) && D_80143160_type4EPartHits == 3) {
            arg0->animFrame += 3;
            if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk0 + 0x1F) {
                if (arg0->anim == 2) {
                    arg0->anim = 8;
                    arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
                } else {
                    arg0->anim = 7;
                    arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
                }
            }
        }
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            ZakoAI_Type4E_EndFlinch_8013E848(arg0);
        }
        break;
    case 9:
        ZakoAI_Type4E_CheckHit_8013E688(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->state = 7;
            if (D_800EC410_game.frame & 1) {
                arg0->anim = 10;
                arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
                D_80143164_type4EAttackSide = 1;
            } else {
                arg0->anim = 11;
                arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
                D_80143164_type4EAttackSide = 0;
            }
        }
        break;
    case 7:
        d = arg0->animFrame - ((Entry *)arg0->animTable)[arg0->anim].unk0;
        if (d == 0x1B) {
            Obj_PlaySE_80055424(arg0, 0x1A);
        } else if (d == 0x10 || d == 0x11) {
            ZakoAI_Type4E_Blow_8013E560(arg0);
        }
        if (ZakoAI_Type4E_CheckPartHit_8013E768(arg0) == 0 && arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            ZakoAI_Type4E_EnterBlowState_8013E7EC(arg0);
        }
        break;
    case 8:
        ZakoAI_Type4E_Blow_8013E560(arg0);
        if (ZakoAI_Type4E_CheckPartHit_8013E768(arg0) == 0 && arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            if (arg0->anim == 5) {
                arg0->anim = 6;
                arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
                D_80143164_type4EAttackSide = 1;
            } else {
                ZakoAI_Type4E_EnterBlowState_8013E7EC(arg0);
            }
        }
        break;
    case 6:
        Zako_ClampAnimFrame_800570F4(arg0, ((Entry *)arg0->animTable)[arg0->anim].unk2);
        arg0->status = 1;
        break;
    }
}
