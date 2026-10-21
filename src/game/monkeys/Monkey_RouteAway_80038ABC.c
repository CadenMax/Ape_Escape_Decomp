#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern MonkeyNode *D_800B4DC0_monkeyNodes;

extern s32 rcos(s32);
extern void Monkey_MarkBlockedLinks_80038074(s32);
extern s32 Monkey_NodeLink_8003388C(s32, s32);
extern void Monkey_PushNode_800350A0(s32);
extern void Monkey_RefreshNodeDest_800355FC(void);
extern s32 Monkey_InRoom29_35_43_800339AC(void);
extern s32 Monkey_RoomConeAngle_80037D8C(void);
extern void Monkey_UpdateDest_80035494(void);
extern s32 Monkey_ReachedDest_8003518C(void);
extern void Monkey_AvoidTargetEdge_80038934(void);
extern void Monkey_ScoreLinks_8003AC74(s32);
extern u16 Monkey_Rand_80032E50(void);

s32 Monkey_RouteAway_80038ABC(s16 force, s16 arg1) {
    s32 lim;
    s16 i;
    s16 link;
    s16 best;
    s16 bestNode;
    s16 score;

    lim = rcos(0x2AA);
    Monkey_MarkBlockedLinks_80038074((s16)D_800B4DC8_curMonkey->nodeHistory[0]);

    if (D_800B4DC8_curMonkey->alerted == 0) {
        for (i = 0; i < D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[0]].openLinkCount; i++) {
            link = Monkey_NodeLink_8003388C((s16)D_800B4DC8_curMonkey->nodeHistory[0], i);
            if (link != D_800B4DC8_curMonkey->avoidNode && D_800B4DC8_curMonkey->linkBlocked[i] != 1) {
                Monkey_PushNode_800350A0(link);
                return 1;
            }
        }

        Monkey_RefreshNodeDest_800355FC();
        return 0;
    }

    if (Monkey_InRoom29_35_43_800339AC() != 0) {
        lim = rcos((Monkey_RoomConeAngle_80037D8C() << 12) / 360);
    }

    Monkey_UpdateDest_80035494();

    if (force != 0 || Monkey_ReachedDest_8003518C() != 0) {
        Monkey_ScoreLinks_8003AC74((s16)D_800B4DC8_curMonkey->nodeHistory[0]);
        best = 0x2000;
        bestNode = -1;

        for (i = 0; i < D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[0]].openLinkCount; i++) {
            link = Monkey_NodeLink_8003388C((s16)D_800B4DC8_curMonkey->nodeHistory[0], i);
            if (link == D_800B4DC8_curMonkey->avoidNode || D_800B4DC8_curMonkey->linkBlocked[i] == 1) {
                continue;
            }

            score = D_800B4DC8_curMonkey->linkTargetDot[i];
            if (score < lim && Monkey_Rand_80032E50() % 100 < 5) {
                best = score;
                bestNode = link;
                break;
            }

            if (score < best) {
                best = score;
                bestNode = link;
            }
        }

        if (arg1 == 0 && !(best < lim)) {
            Monkey_RefreshNodeDest_800355FC();
            return 0;
        }

        if (bestNode >= 0) {
            Monkey_PushNode_800350A0(bestNode);
            return 1;
        }

        if (D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[0]].openLinkCount == 0) {
            return 0;
        }

        for (i = 0; i < D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[0]].openLinkCount; i++) {
            link = Monkey_NodeLink_8003388C((s16)D_800B4DC8_curMonkey->nodeHistory[0], i);
            if (link != D_800B4DC8_curMonkey->avoidNode && D_800B4DC8_curMonkey->linkBlocked[i] != 1) {
                Monkey_PushNode_800350A0(link);
                return 1;
            }
        }

        Monkey_RefreshNodeDest_800355FC();
        return 0;
    }

    Monkey_AvoidTargetEdge_80038934();
    return 1;
}
