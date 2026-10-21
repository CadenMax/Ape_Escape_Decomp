#include "ctx.h"
#include "monkey.h"

extern MonkeyNode *D_800B4DC0_monkeyNodes;
extern Monkey *D_800B4DC8_curMonkey;
extern s32 Monkey_StageKind368OrRoom46_80033A0C(void);
extern s32 Zako_GetStatusBySpawn_80052C6C(s16);

// Unreferenced. Node-trigger test: flag 4 with nodeWait 0, flag 8 with targetDist < node param (not in the
// Monkey_StageKind368OrRoom46 mode), 0x8000 with targetDist >= 0x5DD, 0x10000 with the spawn's zako status 2.
// Monkey_Think's tail tests only the flag 4 and 8 cases, inline.
s32 Monkey_NodeTriggered_80034A4C(s16 node) {
    s32 ret;

    ret = 0;

    if (((D_800B4DC0_monkeyNodes[node].flags & 4) && D_800B4DC8_curMonkey->nodeWait == 0) ||
        ((D_800B4DC0_monkeyNodes[node].flags & 8) && Monkey_StageKind368OrRoom46_80033A0C() == 0 &&
         D_800B4DC8_curMonkey->targetDist < D_800B4DC0_monkeyNodes[node].param) ||
        ((D_800B4DC0_monkeyNodes[node].flags & 0x8000) && D_800B4DC8_curMonkey->targetDist >= 0x5DD) ||
        ((D_800B4DC0_monkeyNodes[node].flags & 0x10000) &&
         Zako_GetStatusBySpawn_80052C6C(D_800B4DC0_monkeyNodes[node].param) == 2)) {
        ret = 1;
    }

    return ret;
}
