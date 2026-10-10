#include "ctx.h"
#include "monkey.h"

extern MonkeyNode *D_800B4DC0_monkeyNodes;

// Splits nav node `node`'s +0x10 into /100 (zako index) and %100 (bone), and writes +0x12 (vertex) to *vertex: the attachment of an object-riding node (flag 0x400).
void Monkey_NodeAttachment_80034B94(s16 node, s16 *zako, s16 *bone, u16 *vertex) {
    s16 temp;

    temp = D_800B4DC0_monkeyNodes[node].param / 100;
    *zako = temp;
    *bone = D_800B4DC0_monkeyNodes[node].param - (temp * 100);
    *vertex = D_800B4DC0_monkeyNodes[node].param2;
}
