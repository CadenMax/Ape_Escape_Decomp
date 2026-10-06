#include "ctx.h"
#include "monkey.h"

// the chase target: only its position is read here
typedef struct Struct800B4DB8 {
    u8 pad0[0x24];
    s16 posX;                           // 0x24 target posX (low 16 bits of Player/RCCar posX)
    s16 pad26;
    s16 posY;                           // 0x28 target posY (low 16 bits of Player/RCCar posY)
    s16 pad2A;
    s16 posZ;                           // 0x2C target posZ (low 16 bits of Player/RCCar posZ)
} Struct800B4DB8;

extern MonkeyNode *D_800B4DC0_monkeyNodes;
extern Monkey *D_800B4DC8_curMonkey;
extern Struct800B4DB8 *D_800B4DB8_monkeyTarget;

extern s32 Monkey_StageKind368OrRoom46_80033A0C(void);
extern u16 Monkey_Rand_80032E50(void);
extern s32 Monkey_NodeLink_8003388C(s16, s16);
extern s32 Monkey_IgnoreTargetDir_80032F44(void);
extern s32 Monkey_InRoom29_35_43_800339AC(void);
extern s32 Monkey_RoomConeAngle_80037D8C(void);
extern s32 Monkey_AvoidConeAngle_80037E0C(void);
extern s32 func_8002FC40(s32);
extern s32 Monkey_IsSwimming_80033C20(void);
extern void Monkey_MarkBlockedLinks_80038074(s16);

s32 Monkey_StepTowardGoal_80038140(s32 force) {
    s16 list[52];
    SVECTOR toTarget;
    s32 speed;
    s32 a;
    s32 i;
    s16 cnt;
    s16 best;
    s16 bestIdx;
    s16 bestId;
    s16 link;
    s16 own;
    s32 val;

    if (Monkey_StageKind368OrRoom46_80033A0C()) {
        return Monkey_NodeLink_8003388C(D_800B4DC8_curMonkey->nodeHistory[0], Monkey_Rand_80032E50() % D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[0]].openLinkCount);
    }
    if (Monkey_IgnoreTargetDir_80032F44() != 0) {
        speed = func_8002FC40(0);
    } else if (Monkey_InRoom29_35_43_800339AC()) {
        speed = func_8002FC40(Monkey_RoomConeAngle_80037D8C());
    } else if ((D_800B4DC8_curMonkey->flags.w >> 26) & 1) {
        speed = func_8002FC40(0x38);
    } else {
        speed = func_8002FC40(Monkey_AvoidConeAngle_80037E0C());
    }
    if (Monkey_IsSwimming_80033C20()) {
        speed <<= 1;
    }
    toTarget.vx = D_800B4DB8_monkeyTarget->posX - D_800B4DC8_curMonkey->posX;
    toTarget.vy = D_800B4DB8_monkeyTarget->posY - D_800B4DC8_curMonkey->posY;
    toTarget.vz = D_800B4DB8_monkeyTarget->posZ - D_800B4DC8_curMonkey->posZ;
    best = -10000;
    bestIdx = -1;
    Monkey_MarkBlockedLinks_80038074(D_800B4DC8_curMonkey->nodeHistory[0]);
    cnt = 0;
    for (i = 0; i < D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[0]].openLinkCount; i++) {
        link = Monkey_NodeLink_8003388C(D_800B4DC8_curMonkey->nodeHistory[0], i);
        if (link != D_800B4DC8_curMonkey->avoidNode && D_800B4DC8_curMonkey->linkBlocked[i] == 0) {
            list[cnt++] = link;
            if (D_800B4DC0_monkeyNodes[link].goalField[D_800B4DC8_curMonkey->nearSlot] > best) {
                best = D_800B4DC0_monkeyNodes[link].goalField[D_800B4DC8_curMonkey->nearSlot];
                bestIdx = i;
                bestId = link;
            }
        }
    }
    own = D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[0]].goalField[D_800B4DC8_curMonkey->nearSlot];
    if (best == 0 && own == 0) {
        if ((D_800B4DC8_curMonkey->flags.w >> 27) & 1) {
            D_800B4DC8_curMonkey->flags.w &= ~0x08000000;
        }
        return -1;
    }
    if (own < best || (s16)force != 0) {
        if (bestIdx >= 0) {
            if (D_800B4DC8_curMonkey->alerted == 0 || Monkey_StageKind368OrRoom46_80033A0C() != 0 || D_800B4DC8_curMonkey->action == 0x3D ||
                D_800B4DC8_curMonkey->linkTargetDot[bestIdx] < speed) {
                return bestId;
            }
        }
        for (i = 0; i < D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[0]].openLinkCount; i++) {
            link = Monkey_NodeLink_8003388C(D_800B4DC8_curMonkey->nodeHistory[0], i);
            if (link != D_800B4DC8_curMonkey->avoidNode && D_800B4DC8_curMonkey->linkBlocked[i] == 0) {
                val = D_800B4DC0_monkeyNodes[link].goalField[D_800B4DC8_curMonkey->nearSlot];
                if (own < val || (best == 0 && own == 0 && val == 0)) {
                    if (D_800B4DC8_curMonkey->alerted == 0 || D_800B4DC8_curMonkey->linkTargetDot[i] < speed) {
                        return link;
                    }
                }
            }
        }
    }
    return -1;
}
