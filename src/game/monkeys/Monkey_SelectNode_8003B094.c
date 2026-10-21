#include "ctx.h"
#include "monkey.h"

extern MonkeyNode *D_800B4DC0_monkeyNodes;
extern Monkey *D_800B4DC8_curMonkey;
extern u8 D_800A4A7C_strSelectNodeFailed[];

extern void Monkey_InRoom29_35_43_800339AC(void);
extern void Monkey_NextGoal_8003ADBC(void);
extern void Monkey_MarkBlockedLinks_80038074(s16);
extern void Monkey_ScoreLinks_8003AC74(s16);
extern s32 Monkey_RouteGoal_80038A3C(s16, s16);
extern s32 Monkey_RouteAway_80038ABC(s16, s16);
extern s32 Monkey_StageKind368OrRoom46_80033A0C(void);
extern s32 Monkey_IsNodeLooping_80035624(void);
extern s32 Monkey_NodeLink_8003388C(s16, s16);
extern u16 Monkey_Rand_80032E50(void);
extern void Monkey_RefreshNodeDest_800355FC(void);
extern void Monkey_StartRandomInPlace_80036404(void);
extern void Monkey_PushNode_800350A0(s16);
extern void Monkey_EnterNode_80040DB0(s16);
extern void Monkey_SetEdge_8003B694(s16, s16);
extern void printf(u8 *, s16);

// Picks the current monkey's next navigation node through Monkey_RouteGoal, else
// Monkey_RouteAway (`force` is passed on; Monkey_RouteGoal gets arg1 only while the monkey is alerted
// (forced to 1 in the Monkey_StageKind368OrRoom46 mode), otherwise 1, and Monkey_RouteAway always gets 1); the node
// history is kept in +0xF2[6]. A failure with arg1 != 0 prints "select node failed(%d)".
u8 Monkey_SelectNode_8003B094(s16 force, s16 arg1) {
    u16 saved[6];
    s32 others[10];
    s32 i;
    s32 best;
    s32 bestVal;
    s32 count;
    s32 score;
    s16 oldNode;
    u8 ret;
    u8 flag;

    ret = 1;
    oldNode = D_800B4DC8_curMonkey->nodeHistory[0];

    for (i = 0; i < 6; i++) {
        saved[i] = D_800B4DC8_curMonkey->nodeHistory[i];
    }

    if (((D_800B4DC8_curMonkey->flags.w >> 27) & 1) &&
        D_800B4DC8_curMonkey->nodeHistory[0] == D_800B4DC8_curMonkey->goalNode) {
        Monkey_InRoom29_35_43_800339AC();
        Monkey_NextGoal_8003ADBC();
    }

    Monkey_MarkBlockedLinks_80038074(D_800B4DC8_curMonkey->nodeHistory[0]);
    Monkey_ScoreLinks_8003AC74(D_800B4DC8_curMonkey->nodeHistory[0]);

    if (D_800B4DC8_curMonkey->alerted == 0) {
        if (Monkey_RouteGoal_80038A3C(force, 1) == 0) {
            Monkey_RouteAway_80038ABC(force, 1);
        }
    } else {
        if (Monkey_StageKind368OrRoom46_80033A0C() != 0) {
            arg1 = 1;
        }

        if (Monkey_RouteGoal_80038A3C(force, arg1) != 0 ||
            (Monkey_StageKind368OrRoom46_80033A0C() == 0 && D_800B4DC8_curMonkey->action != 0x3D &&
             Monkey_RouteAway_80038ABC(force, 1) != 0)) {
            if (!(D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[1]].flags & 0x10000) && arg1 != 1 &&
                Monkey_IsNodeLooping_80035624() != 0) {
                bestVal = 0x40000000;
                Monkey_ScoreLinks_8003AC74(D_800B4DC8_curMonkey->nodeHistory[1]);
                best = -1;
                Monkey_MarkBlockedLinks_80038074(D_800B4DC8_curMonkey->nodeHistory[1]);
                count = 0;

                for (i = 0; i < D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[1]].openLinkCount; i++) {
                    if (Monkey_NodeLink_8003388C(D_800B4DC8_curMonkey->nodeHistory[1], i) != D_800B4DC8_curMonkey->nodeHistory[0] &&
                        Monkey_NodeLink_8003388C(D_800B4DC8_curMonkey->nodeHistory[1], i) != D_800B4DC8_curMonkey->avoidNode &&
                        D_800B4DC8_curMonkey->linkBlocked[i] == 0) {
                        score = D_800B4DC8_curMonkey->linkTargetDot[i];
                        if (score < bestVal) {
                            bestVal = score;
                            best = i;
                        } else if (count < 10) {
                            others[count] = i;
                            count++;
                        }
                    }
                }

                if (best != -1) {
                    D_800B4DC8_curMonkey->nodeHistory[0] = Monkey_NodeLink_8003388C(D_800B4DC8_curMonkey->nodeHistory[1], best);
                    Monkey_RefreshNodeDest_800355FC();
                } else if (count > 0) {
                    D_800B4DC8_curMonkey->nodeHistory[0] = Monkey_NodeLink_8003388C(
                        D_800B4DC8_curMonkey->nodeHistory[1], others[Monkey_Rand_80032E50() % count]);
                    Monkey_RefreshNodeDest_800355FC();
                } else {
                    for (i = 0; i < 6; i++) {
                        D_800B4DC8_curMonkey->nodeHistory[i] = saved[i];
                    }

                    ret = 0;
                    Monkey_StartRandomInPlace_80036404();
                }
            }
        } else if (D_800B4DC8_curMonkey->action == 0x3D) {
            Monkey_PushNode_800350A0(Monkey_NodeLink_8003388C(D_800B4DC8_curMonkey->nodeHistory[0], 0));
            ret = 1;
        } else {
            ret = 0;
        }
    }

    flag = ret;

    if (oldNode != D_800B4DC8_curMonkey->nodeHistory[0]) {
        Monkey_EnterNode_80040DB0(D_800B4DC8_curMonkey->nodeHistory[1]);
    }

    if (flag != 0) {
        Monkey_SetEdge_8003B694(D_800B4DC8_curMonkey->nodeHistory[1], D_800B4DC8_curMonkey->nodeHistory[0]);
    }

    if (arg1 != 0 && flag == 0) {
        printf(D_800A4A7C_strSelectNodeFailed, oldNode);
    }

    return ret;
}
