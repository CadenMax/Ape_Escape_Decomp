#include "ctx.h"
#include "player.h"
#include "zako.h"
#include "game.h"

typedef struct Entry {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
} Entry;

extern Game D_800EC410_game;
extern Player D_800EC2A0_player;
extern s32 D_800EC2D8_playerMoveZ;
extern s32 D_80143168_type4EHitCooldown;
extern s32 D_80143164_type4EAttackSide;
extern s32 D_80143160_type4EPartHits;

extern void ZakoAI_Type4E_Init_8013E8A8(Zako *);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern void Sound_FreeLoopSlot_800881F8(s32);
extern void Zako_ClampAnimFrame_800570F4(Zako *, s32);
extern void Zako_SetTypeModel_80052058(Zako *, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void ZakoAI_Type4E_Blow_8013E560(Zako *);
extern s32 ZakoAI_Type4E_CheckPartHit_8013E768(Zako *);
extern void ZakoAI_Type4E_EndHitReaction_8013E848(Zako *);
extern void ZakoAI_Type4E_CheckHit_8013E688(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void ZakoAI_Type4E_EnterBlowState_8013E7EC(Zako *);

// ZAKO type 0x4E (D_800AF430_zakoHandlers[0x4E]): enemy woken by a monkey signal (monkeySignal == 1); its blow pushes Spike (moveZ = unkA8, or moveX/moveZ = -unkA8/2 in room 9) while unkA8 counts down from 0x78 by 10, and it attacks with its two type-0x50 parts, flinching when a part is hit.
void ZakoAI_Type4E_Update_8013E9D8(Zako *z) {
    s32 d;

    if (((z->flags.w >> 3) & 1) == 0) {
        ZakoAI_Type4E_Init_8013E8A8(z);
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);

    if (D_80143168_type4EHitCooldown != 0) {
        D_80143168_type4EHitCooldown--;
    }

    if (z->unkA8 != 0) {
        z->unkA8 -= 10;

        if (D_800EC410_game.room == 9) {
            D_800EC2A0_player.moveX = -z->unkA8 / 2;
            D_800EC2A0_player.moveZ = -z->unkA8 / 2 - 10;
        } else {
            D_800EC2D8_playerMoveZ = z->unkA8;
        }

        if (z->unkA8 == 0) {
            if (z->loopSE != -1) {
                Sound_FreeLoopSlot_800881F8(z->loopSE);
                z->loopSE = -1;
            }
        }
    }

    switch (z->state) {
    case 1:
        Zako_ClampAnimFrame_800570F4(z, ((Entry *)z->animTable)[z->anim].end);

        if (z->monkeySignal == 1) {
            z->state = 2;
            z->anim = 0;
            z->animFrame = ((Entry *)z->animTable)[0].start;
            Zako_SetTypeModel_80052058(z, 0x4E);
            z->monkeySignal = 0;
        }
        break;
    case 2:
        if (((Entry *)z->animTable)[z->anim].end - 2 < z->animFrame) {
            z->state = 3;
            Obj_Countdown_800558AC(z, 10);
        }
        break;
    case 3:
        Zako_ClampAnimFrame_800570F4(z, ((Entry *)z->animTable)[z->anim].end);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            ZakoAI_Type4E_EnterBlowState_8013E7EC(z);
        }
        break;
    case 4:
        ZakoAI_Type4E_Blow_8013E560(z);

        if (ZakoAI_Type4E_CheckPartHit_8013E768(z) == 0 && Obj_Countdown_800558AC(z, -1) == 0) {
            z->state = 8;
            z->anim = 5;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
            D_80143164_type4EAttackSide = 0;
        }
        break;
    case 5:
        if ((z->anim == 2 || z->anim == 3) && D_80143160_type4EPartHits == 3) {
            z->animFrame += 3;
            if (z->animFrame >= ((Entry *)z->animTable)[z->anim].start + 0x1F) {
                if (z->anim == 2) {
                    z->anim = 8;
                    z->animFrame = ((Entry *)z->animTable)[z->anim].start;
                } else {
                    z->anim = 7;
                    z->animFrame = ((Entry *)z->animTable)[z->anim].start;
                }
            }
        }

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            ZakoAI_Type4E_EndHitReaction_8013E848(z);
        }
        break;
    case 9:
        ZakoAI_Type4E_CheckHit_8013E688(z);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            z->state = 7;

            if (D_800EC410_game.frame & 1) {
                z->anim = 10;
                z->animFrame = ((Entry *)z->animTable)[z->anim].start;
                D_80143164_type4EAttackSide = 1;
            } else {
                z->anim = 11;
                z->animFrame = ((Entry *)z->animTable)[z->anim].start;
                D_80143164_type4EAttackSide = 0;
            }
        }
        break;
    case 7:
        d = z->animFrame - ((Entry *)z->animTable)[z->anim].start;
        if (d == 0x1B) {
            Obj_PlaySE_80055424(z, 0x1A);
        } else if (d == 0x10 || d == 0x11) {
            ZakoAI_Type4E_Blow_8013E560(z);
        }

        if (ZakoAI_Type4E_CheckPartHit_8013E768(z) == 0 && z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            ZakoAI_Type4E_EnterBlowState_8013E7EC(z);
        }
        break;
    case 8:
        ZakoAI_Type4E_Blow_8013E560(z);

        if (ZakoAI_Type4E_CheckPartHit_8013E768(z) == 0 && z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            if (z->anim == 5) {
                z->anim = 6;
                z->animFrame = ((Entry *)z->animTable)[z->anim].start;
                D_80143164_type4EAttackSide = 1;
            } else {
                ZakoAI_Type4E_EnterBlowState_8013E7EC(z);
            }
        }
        break;
    case 6:
        Zako_ClampAnimFrame_800570F4(z, ((Entry *)z->animTable)[z->anim].end);
        z->status = 1;
        break;
    }
}
