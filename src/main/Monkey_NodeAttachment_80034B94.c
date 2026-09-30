#include "ctx.h"

typedef struct {
    u8 unk0[0x10];
    s16 unk10;
    u16 unk12;
    u8 unk14[4];
} Struct800B4DC0;

extern Struct800B4DC0 *D_800B4DC0_monkeyNodes;

// Splits nav node arg0's +0x10 into /100 (zako index) and %100 (bone), and returns +0x12 (vertex): the attachment of an object-riding node (flag 0x400).
void Monkey_NodeAttachment_80034B94(s16 arg0, s16 *arg1, s16 *arg2, u16 *arg3) {
    s16 temp;

    temp = D_800B4DC0_monkeyNodes[arg0].unk10 / 100;
    *arg1 = temp;
    *arg2 = D_800B4DC0_monkeyNodes[arg0].unk10 - (temp * 100);
    *arg3 = D_800B4DC0_monkeyNodes[arg0].unk12;
}
