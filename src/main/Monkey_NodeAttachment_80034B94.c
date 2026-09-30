#include "ctx.h"

typedef struct {
    u8 unk0[0x10];
    s16 unk10;
    u16 unk12;
    u8 unk14[4];
} Struct800B4DC0;

extern Struct800B4DC0 *D_800B4DC0_monkeyNodes;

// Splits nav node `node`'s +0x10 into /100 (zako index) and %100 (bone), and returns +0x12 (vertex): the attachment of an object-riding node (flag 0x400).
void Monkey_NodeAttachment_80034B94(s16 node, s16 *zako, s16 *bone, u16 *vertex) {
    s16 temp;

    temp = D_800B4DC0_monkeyNodes[node].unk10 / 100;
    *zako = temp;
    *bone = D_800B4DC0_monkeyNodes[node].unk10 - (temp * 100);
    *vertex = D_800B4DC0_monkeyNodes[node].unk12;
}
