#include "ctx.h"
#include "monkey.h"

extern MonkeyNode *D_800B4DC0_monkeyNodes;

// Nav node index has any of flags 4, 8, 0x8000, 0x10000 (the node-trigger flags Monkey_EnterNode acts on).
s32 Monkey_NodeHasTrigger_80034A14(s16 index) {
    return (D_800B4DC0_monkeyNodes[index].flags & 0x1800C) != 0;
}
