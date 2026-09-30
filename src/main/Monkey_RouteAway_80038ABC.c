#include "ctx.h"
#include "monkey.h"

typedef struct Room {
    u8 pad0[0xB];
    u8 unkB;
    u8 padC[0x18 - 0xC];
} Room;

extern Monkey *D_800B4DC8_curMonkey;
extern Room *D_800B4DC0_monkeyNodes;

extern s32 func_8002FC40(s32);
extern void Monkey_MarkBlockedLinks_80038074(s32);
extern s32 Monkey_NodeLink_8003388C(s32, s32);
extern void Monkey_PushNode_800350A0(s32);
extern void Monkey_RefreshNodeDest_800355FC(void);
extern s32 func_800339AC(void);
extern s32 Monkey_RoomConeAngle_80037D8C(void);
extern void Monkey_UpdateDest_80035494(void);
extern s32 Monkey_ReachedDest_8003518C(void);
extern void Monkey_AvoidTargetEdge_80038934(void);
extern void Monkey_ScoreLinks_8003AC74(s32);
extern u16 Monkey_Rand_80032E50(void);

s32 Monkey_RouteAway_80038ABC(s16 arg0, s16 arg1) {
    s32 lim;
    s16 i;
    s16 n;
    s16 best;
    s16 bi;
    s16 v;

    lim = func_8002FC40(0x2AA);
    Monkey_MarkBlockedLinks_80038074((s16)D_800B4DC8_curMonkey->nodeHistory[0]);
    if (D_800B4DC8_curMonkey->alerted == 0) {
        for (i = 0; i < D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[0]].unkB; i++) {
            n = Monkey_NodeLink_8003388C((s16)D_800B4DC8_curMonkey->nodeHistory[0], i);
            if (n != D_800B4DC8_curMonkey->avoidNode && D_800B4DC8_curMonkey->nodeBlocked[i] != 1) {
                goto pick1;
            }
        }
        goto fail;
    rand_pick:
        best = v;
        bi = n;
        goto decide;
    }
    if (func_800339AC() != 0) {
        lim = func_8002FC40((Monkey_RoomConeAngle_80037D8C() << 12) / 360);
    }
    Monkey_UpdateDest_80035494();
    if (arg0 == 0 && Monkey_ReachedDest_8003518C() == 0) {
        goto noexit;
    }
    Monkey_ScoreLinks_8003AC74((s16)D_800B4DC8_curMonkey->nodeHistory[0]);
    best = 0x2000;
    bi = -1;
    for (i = 0; i < D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[0]].unkB; i++) {
        n = Monkey_NodeLink_8003388C((s16)D_800B4DC8_curMonkey->nodeHistory[0], i);
        if (n == D_800B4DC8_curMonkey->avoidNode || D_800B4DC8_curMonkey->nodeBlocked[i] == 1) {
            continue;
        }
        v = D_800B4DC8_curMonkey->nodeScore[i];
        if (v < lim && Monkey_Rand_80032E50() % 100 < 5) {
            goto rand_pick;
        }
        if (v < best) {
            best = v;
            bi = n;
        }
    }
decide:
    if (arg1 == 0 && !(best < lim)) {
        goto fail;
    }
    if (bi >= 0) {
        Monkey_PushNode_800350A0(bi);
        return 1;
    }
    if (D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[0]].unkB == 0) {
        return 0;
    }
    for (i = 0; i < D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[0]].unkB; i++) {
        n = Monkey_NodeLink_8003388C((s16)D_800B4DC8_curMonkey->nodeHistory[0], i);
        if (n != D_800B4DC8_curMonkey->avoidNode && D_800B4DC8_curMonkey->nodeBlocked[i] != 1) {
            goto pick3;
        }
    }
fail:
    Monkey_RefreshNodeDest_800355FC();
    return 0;
pick1:
    Monkey_PushNode_800350A0(n);
    return 1;
pick3:
    Monkey_PushNode_800350A0(n);
    return 1;
noexit:
    Monkey_AvoidTargetEdge_80038934();
    return 1;
}
