#include "ctx.h"
#include "monkey.h"

typedef struct {
    s32 unk0;
    s8 pad4[0xC];
    s16 unk10;
    s8 pad12[6];
} Unk4DC0;

extern Unk4DC0 *D_800B4DC0_monkeyNodes;
extern Monkey *D_800B4DC8_curMonkey;
extern s32 func_80033A0C(void);
extern s32 Zako_GetStatusBySpawn_80052C6C(s16);

// Unused copy of the node-trigger test at the end of Monkey_Think (flag 4 wait, 8 near, 0x8000 far, 0x10000 object state 2).
s32 Monkey_NodeTriggered_80034A4C(s16 node) {
    s32 ret;

    ret = 0;
    if (((D_800B4DC0_monkeyNodes[node].unk0 & 4) && D_800B4DC8_curMonkey->nodeWait == 0) ||
        ((D_800B4DC0_monkeyNodes[node].unk0 & 8) && func_80033A0C() == 0 &&
         D_800B4DC8_curMonkey->targetDist < D_800B4DC0_monkeyNodes[node].unk10) ||
        ((D_800B4DC0_monkeyNodes[node].unk0 & 0x8000) && D_800B4DC8_curMonkey->targetDist >= 0x5DD) ||
        ((D_800B4DC0_monkeyNodes[node].unk0 & 0x10000) &&
         Zako_GetStatusBySpawn_80052C6C(D_800B4DC0_monkeyNodes[node].unk10) == 2)) {
        ret = 1;
    }
    return ret;
}
