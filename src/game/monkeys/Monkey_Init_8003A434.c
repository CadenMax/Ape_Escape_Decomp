#include "ctx.h"
#include "monkey.h"
#include "game.h"

typedef struct {
    u8 pad0[2];
    s16 linksOfs;                       // offset of the node link lists; the node table runs from +0x488 up to it
    s16 edgeCount;                      // edges in the edge table
    s16 edgesOfs;                       // offset of the edge table (D_800B4DDC_monkeyEdges)
    s16 startNodes[8][8];               // [monkey][8] candidate start nodes, -1 terminated; the number of non-empty rows is the room's monkey count
} Tbl;

typedef struct {
    u8 pad0[0x18];
    s32 animTableAOfs;                  // offset of the bank-A animTable ({start,end} per anim id; with Game.monkeyAnimA)
} Hdr;

extern Monkey *D_800B4DC8_curMonkey;
extern Hdr *D_800B4DD4_monkeyHeader;
extern Game D_800EC410_game;
extern s16 D_800B4DD8_monkeyNodeCount;
extern s16 D_800AEC48_roomMonkeyCount;
extern Tbl *D_800B4DCC_monkeyRoutes;
extern MonkeyNode *D_800B4DC0_monkeyNodes;
extern MonkeyActionInfo D_800AEA20_monkeyActionInfo[];

extern u16 Monkey_Rand_80032E50(void);
extern void Monkey_CollisionOn_80033028(void);
extern s32 Monkey_EnterNode_80040DB0(s16);
extern void Monkey_NodePos_80034F18(u16, VECTOR *);
extern s32 Monkey_NodeLink_8003388C(s16, s16);
extern void Monkey_RestartAnim_800331D0(void);
extern s32 Monkey_StageKind368OrRoom46_80033A0C(void);
extern void Monkey_UpdateTargetInfo_80039B50(void);
extern u8 Monkey_SelectNode_8003B094(s16, s16);
extern void Monkey_SetEdge_8003B694(s16, s16);
extern void Monkey_DecideCalm_80037928(void);
extern s32 Ground_GetHeight_80043420(s32, s32, s32);
extern void Monkey_FaceDest_80034854(void);
extern void Monkey_SelectLOD_8003A35C(void);
extern void Monkey_SetAction_80033240(s32);

void Monkey_Init_8003A434(s16 monId, u8 startState, u8 slot) {
    VECTOR pos;
    s32 i;
    s32 k;
    s32 node;
    u16 cur;

    D_800B4DC8_curMonkey->id = monId;
    D_800B4DC8_curMonkey->nearSlot = slot;

    if (D_800B4DC8_curMonkey->state == 1) {
        D_800B4DC8_curMonkey->state = startState;

        if (!((D_800B4DC8_curMonkey->flags.w >> 30) & 1) && startState == 4) {
            Monkey_CollisionOn_80033028();
        }

        return;
    }

    D_800B4DC8_curMonkey->state = startState;

    if (startState == 2) {
        return;
    }

    D_800B4DC8_curMonkey->unk154 = -1;
    D_800B4DC8_curMonkey->loopSnd0 = -1;
    D_800B4DC8_curMonkey->flags.w &= ~0x200000;
    D_800B4DC8_curMonkey->unk158 = 0;
    D_800B4DC8_curMonkey->loopSnd1 = -1;
    D_800B4DC8_curMonkey->speed = 0xC8;
    D_800B4DC8_curMonkey->collLife = 0;
    D_800B4DC8_curMonkey->alerted = 0;
    D_800B4DC8_curMonkey->unk8C = 0x64;
    D_800B4DC8_curMonkey->hp = 0x3E8;
    D_800B4DC8_curMonkey->dir.vx = 0x1000;
    D_800B4DC8_curMonkey->toDest.vx = 0x1000;
    D_800B4DC8_curMonkey->shadowSize = 0x50;
    // dir.vy/vz, toDest.vy/vz, angVel: raw stores keep the original order
    *(s16 *)((u8 *)D_800B4DC8_curMonkey + 0x62) = 0;
    *(s16 *)((u8 *)D_800B4DC8_curMonkey + 0x64) = 0;
    *(s16 *)((u8 *)D_800B4DC8_curMonkey + 0x6A) = 0;
    *(s16 *)((u8 *)D_800B4DC8_curMonkey + 0x6C) = 0;
    *(s16 *)((u8 *)D_800B4DC8_curMonkey + 0x84) = 0;
    *(s16 *)((u8 *)D_800B4DC8_curMonkey + 0x86) = 0;
    *(s16 *)((u8 *)D_800B4DC8_curMonkey + 0x88) = 0;
    D_800B4DC8_curMonkey->velDamp = 0xC8;
    D_800B4DC8_curMonkey->goalGroup = 0;
    D_800B4DC8_curMonkey->groupGoalsTaken = 0;
    D_800B4DC8_curMonkey->animTable = (void *)(D_800EC410_game.monkeyData + D_800B4DD4_monkeyHeader->animTableAOfs);

    if (D_800B4DC8_curMonkey->startNodeCount == 0) {
        node = Monkey_Rand_80032E50() % D_800B4DD8_monkeyNodeCount;
    } else {
        { s32 pick = Monkey_Rand_80032E50() % D_800B4DC8_curMonkey->startNodeCount;
        node = D_800B4DCC_monkeyRoutes->startNodes[monId % D_800AEC48_roomMonkeyCount][pick]; }
    }

    if (node == -1) {
        node = Monkey_Rand_80032E50() % D_800B4DD8_monkeyNodeCount;
    }

    for (i = 0; i < 6; i++) {
        D_800B4DC8_curMonkey->nodeHistory[i] = node;
    }

    Monkey_EnterNode_80040DB0(D_800B4DC8_curMonkey->nodeHistory[0]);
    Monkey_NodePos_80034F18(node, &pos);

    if (!(D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[1]].flags & 0x400) || D_800EC410_game.savedMonkeyStates[D_800B4DC8_curMonkey->id] != 5) {
        D_800B4DC8_curMonkey->posX = pos.vx;
        D_800B4DC8_curMonkey->posY = pos.vy;
        D_800B4DC8_curMonkey->posZ = pos.vz;
    }

    for (i = 0; i < 6; i++) {
        D_800B4DC8_curMonkey->nodeHistory[i] = node;
    }

    if (Monkey_StageKind368OrRoom46_80033A0C() != 0) {
        { u16 rnd = Monkey_Rand_80032E50();
        cur = D_800B4DC8_curMonkey->nodeHistory[0];
        k = rnd % D_800B4DC0_monkeyNodes[cur].openLinkCount; }
        D_800B4DC8_curMonkey->nodeHistory[0] = Monkey_NodeLink_8003388C(cur, k);
    }

    if (!((D_800B4DC8_curMonkey->flags.w >> 30) & 1) && startState == 4) {
        Monkey_CollisionOn_80033028();
    }

    D_800B4DC8_curMonkey->contact = 0;
    D_800B4DC8_curMonkey->animData = D_800EC410_game.monkeyAnimA;
    D_800B4DC8_curMonkey->catchFlash = 1;
    D_800B4DC8_curMonkey->dir.pad = 2;
    Monkey_RestartAnim_800331D0();
    D_800B4DC8_curMonkey->radius = 0x40;
    D_800B4DC8_curMonkey->moveX = 0;
    D_800B4DC8_curMonkey->moveY = 0;
    D_800B4DC8_curMonkey->moveZ = 0;

    if (((D_800AEA20_monkeyActionInfo[D_800B4DC8_curMonkey->action].flags >> 4) & 1) && Monkey_StageKind368OrRoom46_80033A0C() == 0) {
        D_800B4DC8_curMonkey->height = -0x100;
    } else {
        D_800B4DC8_curMonkey->height = 0x100;
    }

    if (Monkey_StageKind368OrRoom46_80033A0C() != 0 || (D_800B4DC8_curMonkey->edgeFlags & 0x2000000)) {
        D_800B4DC8_curMonkey->collFlags = -0x4000;
    } else {
        D_800B4DC8_curMonkey->collFlags = -0x8000;
    }

    D_800B4DC8_curMonkey->attack = 0;
    D_800B4DC8_curMonkey->actionTimer = 0;
    D_800B4DC8_curMonkey->goalAge = 0;
    D_800B4DC8_curMonkey->spreadCount = 0;
    D_800B4DC8_curMonkey->popStep = 0;
    D_800B4DC8_curMonkey->flags.w &= ~0x10000000;
    D_800B4DC8_curMonkey->flags.w &= ~0x20000000;
    D_800B4DC8_curMonkey->avoidNode = -1;
    D_800B4DC8_curMonkey->flags.w &= ~0x40000000;
    D_800B4DC8_curMonkey->flags.w &= ~0x80000000;
    D_800B4DC8_curMonkey->flags.w &= ~0x30000;

    if (D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[0]].flags & 0x400) {
        if (D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[1]].openLinkCount == 1) {
            D_800B4DC8_curMonkey->nodeHistory[0] = Monkey_NodeLink_8003388C(D_800B4DC8_curMonkey->nodeHistory[0], 0);
            Monkey_NodePos_80034F18(D_800B4DC8_curMonkey->nodeHistory[0], &pos);
        } else {
            pos.vx += 100;
            pos.vy += 100;
            pos.vz += 100;
        }

        D_800B4DC8_curMonkey->dest = pos;
        Monkey_UpdateTargetInfo_80039B50();
    } else {
        Monkey_NodePos_80034F18(D_800B4DC8_curMonkey->nodeHistory[0], &pos);
        D_800B4DC8_curMonkey->dest = pos;
        D_800B4DC8_curMonkey->posX -= 2;
        D_800B4DC8_curMonkey->posZ -= 2;

        if (D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[0]].flags & 0x40) {
            D_800B4DC8_curMonkey->dest.vx = D_800B4DC8_curMonkey->posX + 500;
            D_800B4DC8_curMonkey->dest.vy = D_800B4DC8_curMonkey->posY;
            D_800B4DC8_curMonkey->dest.vz = D_800B4DC8_curMonkey->posZ + 500;
            Monkey_UpdateTargetInfo_80039B50();
        } else {
            Monkey_UpdateTargetInfo_80039B50();
            Monkey_SelectNode_8003B094(0, 1);
        }
    }

    Monkey_EnterNode_80040DB0(D_800B4DC8_curMonkey->nodeHistory[1]);
    Monkey_SetEdge_8003B694(D_800B4DC8_curMonkey->nodeHistory[1], D_800B4DC8_curMonkey->nodeHistory[0]);
    Monkey_DecideCalm_80037928();

    if (!(D_800B4DC8_curMonkey->edgeFlags & 2) && !(D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[0]].flags & 0x400)) {
        D_800B4DC8_curMonkey->posY = Ground_GetHeight_80043420(D_800B4DC8_curMonkey->posX, D_800B4DC8_curMonkey->posY - 0xC8, D_800B4DC8_curMonkey->posZ);
    }

    Monkey_FaceDest_80034854();
    D_800B4DC8_curMonkey->lod = 0xFF;
    Monkey_SelectLOD_8003A35C();

    if (D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[0]].flags & 0x40) {
        Monkey_SetAction_80033240(0xB);
    }

    if (Monkey_StageKind368OrRoom46_80033A0C() != 0) {
        Monkey_SetAction_80033240(0xB);
    }
}
