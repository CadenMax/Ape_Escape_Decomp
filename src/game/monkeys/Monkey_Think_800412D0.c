#include "ctx.h"
#include "monkey.h"
#include "game.h"

typedef struct {
    u8 pad0[0x18];
    s32 animTableAOfs;                  // offset of the bank-A animTable ({start,end} per anim id; with Game.monkeyAnimA)
    s32 animTableBOfs;                  // offset of the bank-B animTable (node animations, actions 0x32-0x34; with Game.monkeyAnimB)
} Hdr;

extern Monkey *D_800B4DC8_curMonkey;
extern MonkeyNode *D_800B4DC0_monkeyNodes;
extern MonParams *D_800B4DB0_monParams;
extern Hdr *D_800B4DD4_monkeyHeader;
extern MonkeyActionInfo D_800AEA20_monkeyActionInfo[];
extern Game D_800EC410_game;
extern u32 D_800AEC40_monkeyClock;
extern u16 D_800AEC3A_lastCaughtMonkey;

extern s32 Monkey_IsIdleOrLooking_80033B30(void);
extern s32 Monkey_IsSwimming_80033C20(void);
extern void Monkey_UpdateToDest_800347F8(void);
extern void Monkey_FaceDest_80034854(void);
extern void Monkey_StepAnim_800330E8(void);
extern void MonkeyAct_MoveAlert_8003C6F4(void);
extern void MonkeyAct_MoveCalm_8003D9F4(void);
extern void MonkeyAct_InPlace_8003DC9C(void);
extern void MonkeyAct_LookStart_8003F1AC(void);
extern void MonkeyAct_LookHold_8003F328(void);
extern void MonkeyAct_LookEnd_8003F4D4(void);
extern void MonkeyAct_Jump_8003F550(void);
extern void MonkeyAct_JumpPhased_8003F88C(void);
extern void MonkeyAct_JumpUp_8003FD9C(void);
extern void MonkeyAct_Fly_8003CDA4(void);
extern s32 Monkey_ActionRunning_80033A5C(void);
extern void Monkey_DecideCalm_80037928(void);
extern void MonkeyAct_Notice_80040190(void);
extern void Monkey_RestartAnim_800331D0(void);
extern u16 Monkey_Rand_80032E50(void);
extern void memset(void *, s32, s32);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern void Monkey_EndNodeAnim_800359D4(void);
extern void Monkey_Decide_800378E0(void);
extern void MonkeyAct_Dash_8003FB64(void);
extern void MonkeyAct_DashBrake_8003FC28(void);
extern s32 Monkey_SetAction_80033240(s32 a);
extern void Monkey_NodePos_80034F18(u16 arg0, VECTOR *arg1);
extern void Monkey_StartFall_80035D38(void);
extern void MonkeyAct_Fall_8003FCF8(void);
extern void MonkeyAct_AfterFall_8004004C(void);
extern void Monkey_StartLookAtTarget_800363C4(void);
extern void Monkey_TurnToTarget_8003CC5C(s32);
extern void Monkey_Hide_80036B44(void);
extern void func_80036B98(void);
extern s32 Monkey_IsJumping_80033C54(void);
extern s32 Monkey_StageKind368OrRoom46_80033A0C(void);
extern s32 Monkey_EdgeY_80040D1C(s32);
extern s32 Monkey_IsHitReacting_80033CA0(void);
extern s32 Ground_GetHeight_80043420(s32, s32, s32);
extern void Monkey_SpawnSwimBubbles_80039220(void);
extern void Monkey_UpdateSpeed_8003B9E0(void);
extern void Monkey_CollisionOn_80033028(void);
extern void Monkey_CollisionOff_80033088(void);
extern s32 Monkey_CheckHit_80039310(void);
extern void Monkey_FlyHit_80035EC4(void);
extern s32 Game_NoQuitPending_8005DD14(void);
extern s16 Monkey_HitPower_800412A0(void);
extern void Monkey_TakeHit_80035BF0(s32);
extern void Mechanism_Signal_8005B8A0(s32, s16, s32);
extern void Monkeys_SelectNearest_800426E4(void);
extern s32 Monkey_InNodeAnim_80033C00(void);
extern void RotMatrix(SVECTOR *, MATRIX *);
extern void ApplyMatrixSV(MATRIX *, SVECTOR *, SVECTOR *);
extern void VectorNormalSS(SVECTOR *, SVECTOR *);
extern s32 Monkey_TargetNear_800361D4(void);
extern s32 Monkey_NodeHasTrigger_80034A14(s16);
extern int Monkey_AnimId_80032EA4(void);

// AI step for D_800B4DC8_curMonkey (a near monkey). In state 3 it counts down
// catchFlash (+0x90) instead of the action dispatch (the rest of the step still
// runs); otherwise it dispatches on the current action +0x78 to behaviour routines (e.g. actions 2/3/8/9/10/12/...
// -> MonkeyAct_MoveAlert_8003C6F4 or MonkeyAct_MoveCalm_8003D9F4, 0/1/11/22/... -> MonkeyAct_InPlace_8003DC9C,
// 13/16/19/58 -> MonkeyAct_LookStart_8003F1AC). D_800AEA20_monkeyActionInfo[action] holds
// per-action flag bits (+4) consulted along the way.
void Monkey_Think_800412D0(void) {
    VECTOR nodePos;
    MATRIX mat;
    SVECTOR sv2;
    SVECTOR sv;
    s32 flag;
    s32 t;
    s16 k;
    s32 q;
    u8 act;

    if (D_800B4DC8_curMonkey->missileCooldown != 0) {
        D_800B4DC8_curMonkey->missileCooldown--;
    }

    flag = D_800AEA20_monkeyActionInfo[D_800B4DC8_curMonkey->action].flags >> 5;
    flag &= 1;
    D_800B4DC8_curMonkey->flags.w &= ~0x100000;

    if (D_800B4DC8_curMonkey->state == 0 || D_800B4DC8_curMonkey->state == 2) {
        return;
    }

    if (D_800B4DC8_curMonkey->action != 2 && !Monkey_IsIdleOrLooking_80033B30() && D_800B4DC8_curMonkey->action != 3 &&
        D_800B4DC8_curMonkey->action != 8 && D_800B4DC8_curMonkey->action != 10 && !Monkey_IsSwimming_80033C20() &&
        D_800B4DC8_curMonkey->action != 0x1A && D_800B4DC8_curMonkey->action != 0x35) {
        D_800B4DC8_curMonkey->turnSteps = 0;
    }

    if (Monkey_IsSwimming_80033C20()) {
        Monkey_UpdateToDest_800347F8();
    } else if (D_800B4DC8_curMonkey->turnSteps <= 0 && D_800B4DC8_curMonkey->action != 0 && D_800B4DC8_curMonkey->action != 0x42 &&
               !((D_800B4DC8_curMonkey->flags.w >> 25) & 1) && D_800B4DC8_curMonkey->action != 7) {
        Monkey_FaceDest_80034854();
    }

    D_800B4DC8_curMonkey->flags.w &= ~0x2000000;

    if (D_800B4DC8_curMonkey->state == 3) {
        D_800B4DC8_curMonkey->catchFlash--;
    } else {
        if ((D_800AEA20_monkeyActionInfo[D_800B4DC8_curMonkey->action].flags >> 2) & 1) {
            Monkey_StepAnim_800330E8();
        }

        switch (D_800B4DC8_curMonkey->action) {
        case 2:
        case 3:
        case 8:
        case 9:
        case 10:
        case 12:
        case 25:
        case 26:
        case 35:
        case 36:
        case 53:
        case 57:
            if (D_800B4DC8_curMonkey->alerted == 1) {
                MonkeyAct_MoveAlert_8003C6F4();
            } else {
                MonkeyAct_MoveCalm_8003D9F4();
            }
            break;
        case 0:
        case 1:
        case 11:
        case 22:
        case 23:
        case 24:
        case 27:
        case 28:
        case 33:
        case 34:
        case 38:
        case 39:
        case 40:
        case 41:
        case 42:
        case 43:
        case 55:
        case 56:
        case 66:
            MonkeyAct_InPlace_8003DC9C();
            break;
        case 13:
        case 16:
        case 19:
        case 58:
            MonkeyAct_LookStart_8003F1AC();
            break;
        case 14:
        case 17:
        case 20:
        case 59:
            MonkeyAct_LookHold_8003F328();
            break;
        case 15:
        case 18:
        case 21:
        case 60:
            MonkeyAct_LookEnd_8003F4D4();
            break;
        case 4:
        case 29:
            MonkeyAct_Jump_8003F550();
            break;
        case 44:
        case 45:
        case 46:
            MonkeyAct_JumpPhased_8003F88C();
            break;
        case 49:
            MonkeyAct_JumpUp_8003FD9C();
            break;
        case 30:
        case 32:
            MonkeyAct_Fly_8003CDA4();
            break;
        case 54:
            if (!Monkey_ActionRunning_80033A5C()) {
                Monkey_DecideCalm_80037928();
            }
            break;
        case 7:
            MonkeyAct_Notice_80040190();
            break;
        case 50:
            if (Monkey_ActionRunning_80033A5C()) {
                break;
            }

            D_800B4DC8_curMonkey->action = 0x33;
            D_800B4DC8_curMonkey->nodeAnim++;
            Monkey_RestartAnim_800331D0();
            break;
        case 51:
            if (D_800B4DC8_curMonkey->nodeAnim == 7 && (u16)(Monkey_Rand_80032E50() % 10) == 0) {
                memset(&sv, 0, 8);
                sv.vx = D_800B4DC8_curMonkey->posX;
                sv.vy = D_800B4DC8_curMonkey->posY - 0x20;
                sv.vz = D_800B4DC8_curMonkey->posZ;
                sv2 = sv;
                Effect_Spawn_80069918(0x110, &sv2);
            }

            if (D_800B4DC8_curMonkey->targetDist >= D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].sight[7] * 3) {
                if (Monkey_ActionRunning_80033A5C()) {
                    break;
                }

                D_800B4DC8_curMonkey->flags.b[0]++;
                if (D_800B4DC8_curMonkey->flags.b[0] < D_800B4DC8_curMonkey->nodeAnimLoops ||
                    D_800B4DC8_curMonkey->nodeAnimEndless >= D_800B4DC8_curMonkey->nodeAnimLoops) {
                    Monkey_RestartAnim_800331D0();
                    break;
                }
            }

            Monkey_EndNodeAnim_800359D4();
            break;
        case 52:
            if (Monkey_ActionRunning_80033A5C()) {
                break;
            }

            Monkey_Decide_800378E0();
            Monkey_FaceDest_80034854();
            break;
        case 61:
            MonkeyAct_Dash_8003FB64();
            break;
        case 62:
            MonkeyAct_DashBrake_8003FC28();
            break;
        case 63:
            if (!Monkey_ActionRunning_80033A5C()) {
                Monkey_Decide_800378E0();
            }
            break;
        case 5:
        case 65:
            if (Monkey_ActionRunning_80033A5C()) {
                D_800B4DC8_curMonkey->actionTimer++;
                D_800B4DC8_curMonkey->vel.vx = D_800B4DC8_curMonkey->vel.vx * D_800B4DC8_curMonkey->velDamp / 0x8000;
                D_800B4DC8_curMonkey->vel.vy = D_800B4DC8_curMonkey->vel.vy * D_800B4DC8_curMonkey->velDamp / 0x8000;
                D_800B4DC8_curMonkey->vel.vz = D_800B4DC8_curMonkey->vel.vz * D_800B4DC8_curMonkey->velDamp / 0x8000;
                q = (400 - D_800B4DC8_curMonkey->actionTimer * D_800B4DC8_curMonkey->actionTimer) / 250;
                k = (q < 0) ? 0 : q;
                D_800B4DC8_curMonkey->moveX = -D_800B4DC8_curMonkey->vel.vx * k;
                D_800B4DC8_curMonkey->moveZ = -D_800B4DC8_curMonkey->vel.vz * k;
                break;
            }

            if (D_800B4DC8_curMonkey->action == 5) {
                D_800B4DC8_curMonkey->actionTimer = 5;
            } else {
                D_800B4DC8_curMonkey->actionTimer = 0x28;
            }

            Monkey_SetAction_80033240(0x25);
            break;
        case 37:
            if (D_800B4DC8_curMonkey->actionTimer-- > 0) {
                break;
            }

            if (D_800B4DC8_curMonkey->edgeFlags & 0x8000) {
                Monkey_StartFall_80035D38();
                break;
            }

            Monkey_NodePos_80034F18(D_800B4DC8_curMonkey->nodeHistory[0], &nodePos);
            D_800B4DC8_curMonkey->action = 6;
            D_800B4DC8_curMonkey->dest = nodePos;
            Monkey_RestartAnim_800331D0();
            break;
        case 64:
            if (Monkey_ActionRunning_80033A5C()) {
                break;
            }

            if (D_800B4DC8_curMonkey->edgeFlags & 0x8000) {
                Monkey_StartFall_80035D38();
                break;
            }

            if (!D_800B4DC8_curMonkey->alerted) {
                Monkey_StartLookAtTarget_800363C4();
            } else {
                Monkey_Decide_800378E0();
            }
            break;
        case 47:
            MonkeyAct_Fall_8003FCF8();
            break;
        case 48:
            MonkeyAct_AfterFall_8004004C();
            break;
        case 6:
            if (Monkey_ActionRunning_80033A5C()) {
                break;
            }

            if (!D_800B4DC8_curMonkey->alerted) {
                Monkey_StartLookAtTarget_800363C4();
            } else {
                Monkey_Decide_800378E0();
            }
            break;
        }
    }

    if (D_800B4DC8_curMonkey->action == 50 || D_800B4DC8_curMonkey->action == 51 || D_800B4DC8_curMonkey->action == 52) {
        D_800B4DC8_curMonkey->animData = D_800EC410_game.monkeyAnimB;
        D_800B4DC8_curMonkey->animTable = (void *)(D_800EC410_game.monkeyData + D_800B4DD4_monkeyHeader->animTableBOfs);
    } else if (D_800B4DC8_curMonkey->animData != D_800EC410_game.monkeyAnimA) {
        D_800B4DC8_curMonkey->animData = D_800EC410_game.monkeyAnimA;
        D_800B4DC8_curMonkey->animTable = (void *)(D_800EC410_game.monkeyData + D_800B4DD4_monkeyHeader->animTableAOfs);
        Monkey_RestartAnim_800331D0();
    }

    if (D_800B4DC8_curMonkey->alerted == 1 && D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].speed2 == 0) {
        Monkey_TurnToTarget_8003CC5C(0x22);
    }

    if ((D_800B4DC8_curMonkey->edgeFlags & 0x4000) || (D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[1]].flags & 0x10) ||
        D_800B4DC8_curMonkey->action == 0x1D) {
        if (!((D_800B4DC8_curMonkey->flags.w >> 30) & 1)) {
            Monkey_Hide_80036B44();
        }
    } else if ((D_800B4DC8_curMonkey->flags.w >> 30) & 1) {
        func_80036B98();
    }

    if (D_800B4DC8_curMonkey->bodyHitCooldown > 0) {
        D_800B4DC8_curMonkey->bodyHitCooldown--;
    }

    if (!Monkey_ActionRunning_80033A5C()) {
        Monkey_RestartAnim_800331D0();
    }

    if (!Monkey_IsJumping_80033C54() && !(D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[1]].flags & 0x400) &&
        !(D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[0]].flags & 0x40) && (act = D_800B4DC8_curMonkey->action, act != 0x1E) && act != 0x20 && (act < 0x2F || act > 0x30)) {
        if (D_800B4DC8_curMonkey->edgeFlags & 2) {
            if (Monkey_StageKind368OrRoom46_80033A0C() && D_800B4DC8_curMonkey->action == 0x1A) {
                D_800B4DC8_curMonkey->posY = Monkey_EdgeY_80040D1C(1);
            } else if ((D_800B4DC8_curMonkey->edgeFlags & 0x20020) && Monkey_IsHitReacting_80033CA0()) {
                D_800B4DC8_curMonkey->posY = Monkey_EdgeY_80040D1C(0) + 0x100;
            } else {
                D_800B4DC8_curMonkey->posY = Monkey_EdgeY_80040D1C(0);
            }
        } else if (!(D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[0]].flags & 0x400)) {
            D_800B4DC8_curMonkey->posY = Ground_GetHeight_80043420(D_800B4DC8_curMonkey->posX, D_800B4DC8_curMonkey->posY, D_800B4DC8_curMonkey->posZ);
        }
    }

    if (Monkey_IsSwimming_80033C20()) {
        t = D_800AEC40_monkeyClock % 50;
        if (t < 10) {
            Monkey_SpawnSwimBubbles_80039220();
        }
    }

    Monkey_UpdateSpeed_8003B9E0();

    if (D_800B4DC8_curMonkey->nodeWait != 0) {
        D_800B4DC8_curMonkey->nodeWait--;
    }

    if (!flag && ((D_800AEA20_monkeyActionInfo[D_800B4DC8_curMonkey->action].flags >> 5) & 1) && !((D_800B4DC8_curMonkey->flags2 >> 1) & 1) &&
        !((D_800B4DC8_curMonkey->flags.w >> 30) & 1)) {
        Monkey_CollisionOn_80033028();
    } else if (flag && !((D_800AEA20_monkeyActionInfo[D_800B4DC8_curMonkey->action].flags >> 5) & 1)) {
        Monkey_CollisionOff_80033088();
    }

    if (D_800B4DC8_curMonkey->hitCooldown != 0) {
        D_800B4DC8_curMonkey->hitCooldown--;
    }

    if (D_800B4DC8_curMonkey->state == 4 && !Monkey_StageKind368OrRoom46_80033A0C() && !((D_800B4DC8_curMonkey->flags.w >> 30) & 1) &&
        Monkey_CheckHit_80039310()) {
        if (D_800B4DC8_curMonkey->action == 0x20) {
        } else if (D_800B4DC8_curMonkey->action == 0x1E && D_800B4DC8_curMonkey->flyTime > 0xF0) {
            if (D_800B4DC8_curMonkey->hitKind == 0xB) {
                Monkey_FlyHit_80035EC4();
                D_800B4DC8_curMonkey->hp -= 0xC8;
            }
        } else if (D_800B4DC8_curMonkey->hitKind == 8 && Game_NoQuitPending_8005DD14()) {
            D_800B4DC8_curMonkey->state = 3;
            Monkey_CollisionOff_80033088();
            D_800AEC3A_lastCaughtMonkey = D_800B4DC8_curMonkey->id;
        } else if (D_800B4DC8_curMonkey->hitKind == 0xB && D_800B4DC8_curMonkey->hitCooldown == 0 && !(D_800B4DC8_curMonkey->edgeFlags & 0x80000)) {
            if ((D_800B4DC8_curMonkey->edgeFlags & 0x8000) ||
                (!(D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[0]].flags & 0x400) &&
                 D_800B4DC8_curMonkey->action != 0x1A && D_800B4DC8_curMonkey->action != 0x35 && D_800B4DC8_curMonkey->action != 9 &&
                 !Monkey_IsSwimming_80033C20())) {
                t = D_800AEA20_monkeyActionInfo[D_800B4DC8_curMonkey->action].flags & 3;
                if (t == 1) {
                    Monkey_SetAction_80033240(0x40);
                } else if (t >= 2) {
                    switch (Monkey_HitPower_800412A0()) {
                    case 0x10:
                    default:
                        D_800B4DC8_curMonkey->hp -= 300;
                        Monkey_TakeHit_80035BF0(0x40);
                        break;
                    case 0x20:
                        D_800B4DC8_curMonkey->hp -= 400;
                        Monkey_TakeHit_80035BF0(5);
                        break;
                    case 0x30:
                        D_800B4DC8_curMonkey->hp -= 500;
                        Monkey_TakeHit_80035BF0(0x41);
                        break;
                    }
                }
            }
        }
    }

    if (D_800EC410_game.room == 0x46 && D_800B4DC8_curMonkey->hp < 0) {
        Mechanism_Signal_8005B8A0(10, 0, 0);
        D_800B4DC8_curMonkey->state = 2;
        Monkeys_SelectNearest_800426E4();
        return;
    }

    if (D_800B4DC8_curMonkey->catchFlash == 0) {
        D_800B4DC8_curMonkey->state = 2;
        Monkeys_SelectNearest_800426E4();
    }

    if (D_800B4DC8_curMonkey->action != 9 && !Monkey_InNodeAnim_80033C00() && D_800B4DC8_curMonkey->action != 0x29 && D_800B4DC8_curMonkey->action != 0x2B) {
        RotMatrix(&D_800B4DC8_curMonkey->angVel, &mat);
        ApplyMatrixSV(&mat, &D_800B4DC8_curMonkey->dir, &D_800B4DC8_curMonkey->dir);
        VectorNormalSS(&D_800B4DC8_curMonkey->dir, &D_800B4DC8_curMonkey->dir);
    }

    D_800B4DC8_curMonkey->dirCopy = D_800B4DC8_curMonkey->dir;

    if (((D_800B4DC8_curMonkey->flags.h[1] & 3) == 1 || (D_800B4DC8_curMonkey->flags.h[1] & 3) == 2) && D_800B4DC8_curMonkey->popStep <= 0) {
        D_800B4DC8_curMonkey->popStep++;
    } else if (D_800B4DC8_curMonkey->alerted == 0 && ((D_800AEA20_monkeyActionInfo[D_800B4DC8_curMonkey->action].flags >> 6) & 1) && Monkey_TargetNear_800361D4()) {
        if (!Monkey_NodeHasTrigger_80034A14(D_800B4DC8_curMonkey->nodeHistory[1]) ||
            ((D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[1]].flags & 4) && D_800B4DC8_curMonkey->nodeWait == 0) ||
            ((D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[1]].flags & 8) && !Monkey_StageKind368OrRoom46_80033A0C() &&
             D_800B4DC8_curMonkey->targetDist < D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[1]].param)) {
            if (D_800B4DC8_curMonkey->action == 0x33) {
                Monkey_EndNodeAnim_800359D4();
            } else if (D_800B4DC8_curMonkey->action != 0x34) {
                Monkey_StartLookAtTarget_800363C4();
            }
        }
    }

    if (((D_800B4DC8_curMonkey->flags.w >> 19) & 1) && !Monkey_IsIdleOrLooking_80033B30()) {
        D_800B4DC8_curMonkey->flags.w &= ~0x80000;
    }

    D_800B4DC8_curMonkey->animId = Monkey_AnimId_80032EA4();

    if (((D_800AEA20_monkeyActionInfo[D_800B4DC8_curMonkey->action].flags >> 4) & 1) && !Monkey_StageKind368OrRoom46_80033A0C()) {
        D_800B4DC8_curMonkey->height = -0x100;
    } else {
        D_800B4DC8_curMonkey->height = 0x100;
    }

    if (D_800B4DC8_curMonkey->action == 0x1E || D_800B4DC8_curMonkey->action == 0x20) {
        D_800B4DC8_curMonkey->height = 0x100;
    }
}
