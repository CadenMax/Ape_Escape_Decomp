#include "ctx.h"
#include "monkey.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    u16 start;                          // animation start frame
    u16 pad2;
    u32 pad4;
} Key;

extern Monkey *D_800B4DC8_curMonkey;
extern MonkeyNode *D_800B4DC0_monkeyNodes;
extern MonParams *D_800B4DB0_monParams;
extern MonkeyActionInfo D_800AEA20_monkeyActionInfo[];
extern u32 D_800AEC40_monkeyClock;
extern s32 D_800AEC3C_monkeyTick;
extern Game D_800EC410_game;

extern s32 Monkey_DetectTarget_800405E4(s32 a);
extern s32 Monkey_AlertVoice_800356E0(void);
extern s32 Monkey_QueueVoice_80033764(s32 a, s32 b);
extern s32 Monkey_LostSightLimit_80033020(void);
extern s32 Monkey_ActionRunning_80033A5C(void);
extern void Monkey_RestartAnim_800331D0(void);
extern s32 Monkey_SetAction_80033240(s32 a);
extern s32 Zako_GetStatusBySpawn_80052C6C(s16);
extern void Monkey_StartHop_80036480(void);
extern void Monkey_RefreshNodeDest_800355FC(void);
extern void Monkey_NodePos_80034F18(u16 arg0, VECTOR *arg1);
extern void VectorNormalSS(SVECTOR *, SVECTOR *);
extern s32 Ground_GetHeight_80043420(s32, s32, s32);
extern s32 Monkey_PickAttack_800373AC(void);
extern u16 Monkey_Rand_80032E50(void);
extern s32 Monkey_LookVoice_80035770(void);
extern s32 Monkey_StageKind368OrRoom46_80033A0C(void);
extern void Monkey_DecideAlert_80037570(void);
extern s32 Monkey_InRoom29_35_43_800339AC(void);
extern void Monkey_StartNotice_80035800(void);
extern void Zako_SignalBySpawn_80052CC0(s16, s32);
extern void Monkey_FireMissile_80033E10(void);
extern void Monkey_FireGun_80033E6C(s16 arg0);
extern int Monkey_AnimId_80032EA4(void);
extern void Monkey_ThrowStone_800343D0(void);
extern void Monkey_ThrowCoconut_8003442C(void);
extern void Monkey_SpawnWeapon_80033CEC(s32 arg0);
extern void Monkey_DecideCalm_80037928(void);
extern s32 Monkey_NodeHasTrigger_80034A14(s16 index);
extern void Monkey_Decide_800378E0(void);
extern void Monkey_TurnToTarget_8003CC5C(s32);

#define FLAG3(st) ((D_800AEA20_monkeyActionInfo[st].flags >> 3) & 1)

void MonkeyAct_InPlace_8003DC9C(void) {
    VECTOR pos0;
    VECTOR pos1;
    Monkey *q1;
    Monkey *q7;
    MonkeyNode *s2, *s5, *s8, *s9;
    u32 fl5, fl8, fl9;
    s32 objIdx, st4, st6, st10;
    u8 c;
    s32 st3;
    Monkey *pq;
    MonkeyNode *s;
    MonParams *z;
    s32 lostCount;
    s32 st;
    u32 fl;
    Monkey **pp;
    MonkeyNode **ps;
    Monkey *p;
    Monkey *p6;

    p = D_800B4DC8_curMonkey;
    if (D_800B4DC0_monkeyNodes[p->nodeHistory[1]].flags & 0x400) {
        if (p->alerted == 0) {
            if (Monkey_DetectTarget_800405E4(1) == 0) {
                goto check;
            }
            Monkey_QueueVoice_80033764(Monkey_AlertVoice_800356E0(), 0);
            D_800B4DC8_curMonkey->alerted = 1;
            D_800B4DC8_curMonkey->flags.b[1] = 0;
        } else {
            lostCount = p->flags.b[1];
            if (lostCount >= Monkey_LostSightLimit_80033020()) {
                D_800B4DC8_curMonkey->alerted = 0;
                D_800B4DC8_curMonkey->flags.b[1] = 0;
            } else if (D_800AEC40_monkeyClock % 300 == 0 && Monkey_DetectTarget_800405E4(1) == 0) {
                D_800B4DC8_curMonkey->flags.b[1]++;
            }
        }
    check:
        if (FLAG3(D_800B4DC8_curMonkey->action) && Monkey_ActionRunning_80033A5C() == 0) {
            if (D_800B4DC8_curMonkey->shotsLeft > 0) {
                Monkey_RestartAnim_800331D0();
            } else {
                Monkey_SetAction_80033240(0x29);
            }
        }
        {
        Monkey *p2 = D_800B4DC8_curMonkey;
        s32 st2;
        if (p2->action == 0x29 || FLAG3(st2 = p2->action)) {
            if (Zako_GetStatusBySpawn_80052C6C(D_800B4DC0_monkeyNodes[p2->nodeHistory[0]].param / 100) == 1) {
                u16 t;
                Monkey *p3;
                Monkey_StartHop_80036480();
                p3 = D_800B4DC8_curMonkey;
                t = p3->nodeHistory[0];
                p3->nodeHistory[0] = p3->nodeHistory[1];
                p3->nodeHistory[1] = t;
                Monkey_RefreshNodeDest_800355FC();
            } else {
                Monkey *p4;
                Monkey *p5;
                Monkey_NodePos_80034F18(D_800B4DC8_curMonkey->nodeHistory[1], &pos1);
                Monkey_NodePos_80034F18(D_800B4DC8_curMonkey->nodeHistory[0], &pos0);
                p4 = D_800B4DC8_curMonkey;
                p4->dest.vx = pos0.vx;
                p4->dest.vy = pos0.vy;
                p4->dest.vz = pos0.vz;
                p4->dir.vx = pos0.vx - pos1.vx;
                p4->dir.vy = 0;
                p4->dir.vz = pos0.vz - pos1.vz;
                VectorNormalSS((SVECTOR *)&p4->dir, (SVECTOR *)&p4->dir);
                p5 = D_800B4DC8_curMonkey;
                p5->posX = pos1.vx;
                p5->posY = pos1.vy + 0x32;
                p5->posZ = pos1.vz;
                if (!(p5->edgeFlags & 2) && !(D_800B4DC0_monkeyNodes[p5->nodeHistory[0]].flags & 0x400)) {
                    D_800B4DC8_curMonkey->posY = Ground_GetHeight_80043420(p5->posY, p5->posY - 0x32, p5->posZ);
                }
            }
            if (Monkey_ActionRunning_80033A5C() == 0) {
                if (((D_800B4DC8_curMonkey->flags.w >> 23) & 1) && Monkey_PickAttack_800373AC() != 0x64) {
                    return;
                }
                Monkey_RestartAnim_800331D0();
            }
        } else if (p2->action == 0x2A) {
            s16 ground;
            s32 hop;
            hop = p2->hopCount;
            p2->posY = p2->hopBaseY - hop * 100 + hop * 4 * hop;
            p2->hopCount++;
            q1 = D_800B4DC8_curMonkey;
            ground = Ground_GetHeight_80043420(q1->posX, q1->posY, q1->posZ);
            if (ground < q1->posY) {
                Monkey_SetAction_80033240(0x2B);
                D_800B4DC8_curMonkey->dir.vx = 0x1000;
                D_800B4DC8_curMonkey->dir.vy = 0;
                D_800B4DC8_curMonkey->dir.vz = 0;
                D_800B4DC8_curMonkey->angVel.vx = 0;
                D_800B4DC8_curMonkey->angVel.vy = 0;
                D_800B4DC8_curMonkey->angVel.vz = 0;
                D_800B4DC8_curMonkey->posY = ground;
            }
            if (Monkey_ActionRunning_80033A5C() == 0) {
                Monkey_RestartAnim_800331D0();
            }
        } else if (p2->action == 0x2B) {
            if (Monkey_ActionRunning_80033A5C() == 0) {
                Monkey_RestartAnim_800331D0();
                return;
            }
        }
        }
        if (!FLAG3(D_800B4DC8_curMonkey->action)) {
            return;
        }
    } else {
        if (D_800B4DC0_monkeyNodes[p->nodeHistory[0]].flags & 0x40) {
            objIdx = D_800B4DC0_monkeyNodes[p->nodeHistory[0]].param;
            p->posX = D_800EC410_game.roomObjs[objIdx].x;
            p->posY = D_800EC410_game.roomObjs[objIdx].y;
            p->posZ = D_800EC410_game.roomObjs[objIdx].z;
            D_800B4DC8_curMonkey->posY = Ground_GetHeight_80043420(p->posX, p->posY - 0x40, p->posZ);
        }
    }
    p6 = D_800B4DC8_curMonkey;
    if (p6->action == 1 && p6->idleWait-- <= 0) {
        if (!((p6->flags.w >> 19) & 1)) {
            s32 lim;
            if (p6->targetDist >= 2000) {
                goto rnd;
            }
            lim = 2000 - p6->targetDist;
            if ((u16)(Monkey_Rand_80032E50() % 2000) >= lim) {
                goto rnd;
            }
            if ((u16)(Monkey_Rand_80032E50() % 10) >= 3) {
                goto rnd;
            }
        }
        {
            s32 angle;
            Monkey *p7 = D_800B4DC8_curMonkey;
            angle = p7->targetAngle;
            if ((p7->flags.w >> 19) & 1) {
                Monkey_QueueVoice_80033764(Monkey_LookVoice_80035770(), 0);
            }
            if ((u32)(angle - 0x156) < 0x555) {
                D_800B4DC8_curMonkey->action = 0xD;
                Monkey_RestartAnim_800331D0();
                return;
            } else if ((u32)(angle - 0x556) < 0x555) {
                D_800B4DC8_curMonkey->action = 0x13;
                Monkey_RestartAnim_800331D0();
                return;
            } else if ((u32)(angle - 0x956) < 0x555) {
                D_800B4DC8_curMonkey->action = 0x10;
                Monkey_RestartAnim_800331D0();
                return;
            } else if ((u32)angle < 0x2E4 || (u32)(angle - 0xD1D) < 0x2E4) {
                D_800B4DC8_curMonkey->action = 0x3A;
            } else {
                goto end1;
            }
            goto after;
        }
    rnd:
        switch (Monkey_Rand_80032E50() & 3) {
        case 0:
            D_800B4DC8_curMonkey->action = 0xD;
            break;
        case 1:
            D_800B4DC8_curMonkey->action = 0x10;
            break;
        case 2:
            D_800B4DC8_curMonkey->action = 0x13;
            break;
        case 3:
            D_800B4DC8_curMonkey->action = 0x3A;
            break;
        }
    after:
        Monkey_RestartAnim_800331D0();
        return;
    }
    if (Monkey_ActionRunning_80033A5C() != 0) {
        if (Monkey_StageKind368OrRoom46_80033A0C() != 0 && D_800B4DC8_curMonkey->action == 0xB && D_800EC410_game.transitionReq.b == 3) {
            Monkey_DecideAlert_80037570();
            D_800AEC3C_monkeyTick = 0;
        }
        st4 = D_800B4DC8_curMonkey->action;
        if (st4 == 1 && (D_800AEC40_monkeyClock + D_800B4DC8_curMonkey->id) % 3 == 0 && Monkey_DetectTarget_800405E4(1) != 0) {
            if (Monkey_InRoom29_35_43_800339AC() != 0 || !((D_800AEA20_monkeyActionInfo[D_800B4DC8_curMonkey->action].flags >> 6) & 1)) {
                Monkey_QueueVoice_80033764(Monkey_AlertVoice_800356E0(), 0);
                Monkey_DecideAlert_80037570();
            } else {
                D_800B4DC8_curMonkey->alerted = st4;
                Monkey_StartNotice_80035800();
            }
            return;
        }
        fl5 = D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[1]].flags;
        if (fl5 & 0x10000) {
            if (Zako_GetStatusBySpawn_80052C6C(D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[1]].param) == 2) {
                goto call7570;
            }
            if (Zako_GetStatusBySpawn_80052C6C(D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[1]].param) == 1) {
                goto call7570;
            }
            if ((D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[1]].flags & 0x10000) && (u16)(Monkey_Rand_80032E50() % 20) == 0) {
                Zako_SignalBySpawn_80052CC0(D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[1]].param, 3);
            }
            goto tail;
        }
        if (!(fl5 & 0x400)) {
            if (!FLAG3(D_800B4DC8_curMonkey->action)) {
                goto tail;
            }
            if (D_800B4DC8_curMonkey->shotsLeft <= 0) {
            call7570:
                Monkey_DecideAlert_80037570();
                goto tail;
            }
        }
        st6 = D_800B4DC8_curMonkey->action;
        if (!FLAG3(st6)) {
            goto tail;
        }
        if (D_800B4DC8_curMonkey->shotsLeft <= 0) {
            goto tail;
        }
        if (st6 == 0x22) {
            if (D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].attacks[1].count != 0 && D_800B4DC8_curMonkey->targetDist >= D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].attacks[1].minDist && D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].attacks[1].maxDist >= D_800B4DC8_curMonkey->targetDist) {
                if (D_800AEC40_monkeyClock % 5 == 0) {
                    Monkey_FireMissile_80033E10();
                }
                goto tail;
            }
        }
        if (D_800B4DC8_curMonkey->action == 0x21) {
            if (D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].attacks[0].count != 0 && D_800B4DC8_curMonkey->targetDist >= D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].attacks[0].minDist && D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].attacks[0].maxDist >= D_800B4DC8_curMonkey->targetDist) {
                Monkey_FireGun_80033E6C(0);
                goto tail;
            }
        }
        if (D_800B4DC8_curMonkey->action == 0x38) {
            if (D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].attacks[5].count != 0 && D_800B4DC8_curMonkey->targetDist >= D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].attacks[5].minDist && D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].attacks[5].maxDist >= D_800B4DC8_curMonkey->targetDist) {
                Monkey_FireGun_80033E6C(5);
                goto tail;
            }
        }
        if (D_800B4DC8_curMonkey->action == 0x1C) {
            if (D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].attacks[4].count != 0 && D_800B4DC8_curMonkey->targetDist >= D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].attacks[4].minDist && D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].attacks[4].maxDist >= D_800B4DC8_curMonkey->targetDist) {
                if (((Key *)D_800B4DC8_curMonkey->animTable)[Monkey_AnimId_80032EA4()].start == D_800B4DC8_curMonkey->animFrame - 10) {
                    Monkey_ThrowStone_800343D0();
                }
                goto tail;
            }
        }
        if (D_800B4DC8_curMonkey->action == 0x1B) {
            if (D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].attacks[3].count != 0 && D_800B4DC8_curMonkey->targetDist >= D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].attacks[3].minDist && D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].attacks[3].maxDist >= D_800B4DC8_curMonkey->targetDist) {
                if (((Key *)D_800B4DC8_curMonkey->animTable)[Monkey_AnimId_80032EA4()].start == D_800B4DC8_curMonkey->animFrame - 0x19) {
                    Monkey_ThrowCoconut_8003442C();
                }
                goto tail;
            }
        }
        if (D_800B4DC8_curMonkey->action == 0x37) {
            if (D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].attacks[7].count != 0 && D_800B4DC8_curMonkey->targetDist >= D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].attacks[7].minDist && D_800B4DB0_monParams[D_800B4DC8_curMonkey->id].attacks[7].maxDist >= D_800B4DC8_curMonkey->targetDist) {
                if ((D_800B4DC8_curMonkey->animFrame - ((Key *)D_800B4DC8_curMonkey->animTable)[Monkey_AnimId_80032EA4()].start) % 10 == 3 ||
                    (D_800B4DC8_curMonkey->animFrame - ((Key *)D_800B4DC8_curMonkey->animTable)[Monkey_AnimId_80032EA4()].start) % 10 == 7) {
                    Monkey_SpawnWeapon_80033CEC(3);
                    Monkey_QueueVoice_80033764(0x48, 0);
                }
                goto tail;
            }
        }
        D_800B4DC8_curMonkey->shotsLeft--;
        goto tail;
    }
    if (Monkey_StageKind368OrRoom46_80033A0C() != 0 && D_800EC410_game.transitionReq.b != 3) {
        goto call31d0;
    }
    q7 = D_800B4DC8_curMonkey;
    if (q7->action == 0x37) {
        q7->shotsLeft--;
        q7->actionTime++;
        if (D_800B4DC8_curMonkey->shotsLeft <= 0) {
            Monkey_SpawnWeapon_80033CEC(4);
        }
        goto tail31d0;
    }
    if (!(D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[1]].flags & 0x400) && FLAG3(D_800B4DC8_curMonkey->action) && D_800B4DC8_curMonkey->shotsLeft <= 0) {
        Monkey_DecideAlert_80037570();
        goto tail31d0;
    }
    if (!(D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[1]].flags & 0x400) && FLAG3(D_800B4DC8_curMonkey->action) && D_800B4DC8_curMonkey->shotsLeft > 0) {
    call31d0:
        Monkey_RestartAnim_800331D0();
        goto tail31d0;
    }
    pp = &D_800B4DC8_curMonkey;
    ps = &D_800B4DC0_monkeyNodes;
    pq = *pp;
    fl8 = (*ps)[pq->nodeHistory[1]].flags;
    if (fl8 & 0x10000) {
        if (Zako_GetStatusBySpawn_80052C6C((*ps)[pq->nodeHistory[1]].param) != 2) {
            goto tail31d0;
        }
    call7570b:
        Monkey_DecideAlert_80037570();
        goto tail31d0;
    }
    c = pq->action;
    if (c == 0x27 || c == 0x28 || c == 0x17 || c == 0x18 || c == 0x29) {
        Monkey_DecideCalm_80037928();
        return;
    }
    if (((*ps)[pq->nodeHistory[0]].flags & 0x40) || c == 1) {
    end1:
        Monkey_RestartAnim_800331D0();
        // do/while(0): stops jump optimisation merging this tail with the other RestartAnim returns; needed for the byte match
        do {
            return;
        } while (0);
    }
    st3 = pq->action;
    if (FLAG3(st3)) {
        goto f0e0;
    }
    if (pq->action == 0x1C && pq->shotsLeft <= 0) {
        goto f0e0;
    }
    if (pq->action == 0x37 && pq->shotsLeft <= 0) {
        goto f0e0;
    }
    if (pq->action == 0x21 && pq->shotsLeft <= 0) {
        goto f0e0;
    }
    if (pq->action == 0x38 && pq->shotsLeft <= 0) {
        goto f0e0;
    }
    if (pq->action == 0x1B && pq->shotsLeft <= 0) {
        goto f0e0;
    }
    if ((fl8 & 4) && pq->nodeWait == 0) {
        goto f0e0;
    }
    if (((*ps)[(*pp)->nodeHistory[1]].flags & 8) && Monkey_StageKind368OrRoom46_80033A0C() == 0 &&
        (*pp)->targetDist < (*ps)[(*pp)->nodeHistory[1]].param) {
        goto f0e0;
    }
    fl9 = D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[1]].flags;
    if ((fl9 & 0x8000) && D_800B4DC8_curMonkey->targetDist >= 0x5DD) {
        goto f0e0;
    }
    if ((fl9 & 0x10000) && Zako_GetStatusBySpawn_80052C6C(D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[1]].param) == 2) {
        goto f0e0;
    }
    if (D_800B4DC8_curMonkey->alerted == 1 && !FLAG3(D_800B4DC8_curMonkey->action) && Monkey_NodeHasTrigger_80034A14(D_800B4DC8_curMonkey->nodeHistory[1]) == 0) {
        goto f0e0;
    }
    if (D_800B4DC8_curMonkey->action == 0x37) {
        goto tail31d0;
    }
    if (!(D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[1]].flags & 0x10000) && Monkey_NodeHasTrigger_80034A14(D_800B4DC8_curMonkey->nodeHistory[1]) == 0 &&
        (D_800AEC40_monkeyClock + D_800B4DC8_curMonkey->id + 3) % 150 == 0 && Monkey_DetectTarget_800405E4(1) == 0) {
        goto f0e0;
    }
    if (D_800B4DC8_curMonkey->action == 0x37 || Monkey_NodeHasTrigger_80034A14(D_800B4DC8_curMonkey->nodeHistory[1]) != 0 || D_800B4DC8_curMonkey->targetDist >= 200) {
        goto tail31d0;
    }
f0e0:
    if (D_800B4DC8_curMonkey->action == 0xB && (u32)(D_800B4DC8_curMonkey->targetDist - 300) >= 0x4B1) {
        goto call7570b;
    }
    Monkey_Decide_800378E0();
tail31d0:
    Monkey_RestartAnim_800331D0();
tail:
    st10 = D_800B4DC8_curMonkey->action;
    if (st10 == 0x1C || st10 == 0x21 || st10 == 0x38) {
        Monkey_TurnToTarget_8003CC5C(0xAA);
    } else if (st10 == 0xB && Monkey_StageKind368OrRoom46_80033A0C() == 0) {
        Monkey_TurnToTarget_8003CC5C(0x11C);
    } else if (D_800B4DC8_curMonkey->action == 0x37) {
        Monkey_TurnToTarget_8003CC5C(0x1FE);
    }
}
