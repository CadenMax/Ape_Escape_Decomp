#include "ctx.h"

typedef struct UnkB4DC0 {
    u8 unk00[0x10];
    u16 unk10;
    u16 unk12;
    u8 unk14[0x4];
} UnkB4DC0;

extern UnkB4DC0 *D_800B4DC0_monkeyNodes;
extern u16 D_800AEC4C[];

// Splits nav node arg0's +0x10/+0x12 into D_800AEC4C[x/100] (anim id), x%100 (direction), y/100, y%100 (counts); used by Monkey_StartNodeAnim.
void Monkey_NodeAnimParams_80034C28(s16 arg0, u16 *arg1, s16 *arg2, s16 *arg3, s16 *arg4) {
    s16 temp;

    *arg1 = D_800AEC4C[(s16)((s16)D_800B4DC0_monkeyNodes[arg0].unk10 / 100)];
    temp = (s16)D_800B4DC0_monkeyNodes[arg0].unk10 / 100;
    *arg2 = D_800B4DC0_monkeyNodes[arg0].unk10 - (temp * 100);
    temp = (s16)D_800B4DC0_monkeyNodes[arg0].unk12 / 100;
    *arg3 = temp;
    *arg4 = D_800B4DC0_monkeyNodes[arg0].unk12 - (temp * 100);
}
