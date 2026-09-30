#include "ctx.h"

typedef struct UnkB4DC0 {
    u8 unk00[0x10];
    u16 unk10;
    u16 unk12;
    u8 unk14[0x4];
} UnkB4DC0;

extern UnkB4DC0 *D_800B4DC0_monkeyNodes;
extern u16 D_800AEC4C_nodeAnimIds[];

// Splits nav node `node`'s +0x10/+0x12 into D_800AEC4C_nodeAnimIds[x/100] (anim id), x%100 (direction), y/100, y%100 (counts); used by Monkey_StartNodeAnim.
void Monkey_NodeAnimParams_80034C28(s16 node, u16 *anim, s16 *dir, s16 *countA, s16 *countB) {
    s16 temp;

    *anim = D_800AEC4C_nodeAnimIds[(s16)((s16)D_800B4DC0_monkeyNodes[node].unk10 / 100)];
    temp = (s16)D_800B4DC0_monkeyNodes[node].unk10 / 100;
    *dir = D_800B4DC0_monkeyNodes[node].unk10 - (temp * 100);
    temp = (s16)D_800B4DC0_monkeyNodes[node].unk12 / 100;
    *countA = temp;
    *countB = D_800B4DC0_monkeyNodes[node].unk12 - (temp * 100);
}
