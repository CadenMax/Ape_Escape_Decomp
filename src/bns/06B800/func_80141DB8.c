#include "ctx.h"

typedef struct Thing {
    u16 unk00;
    u16 unk02;
    u16 unk04;
    u8  pad06[8];
    s16 unk0E;
    u8  pad10[0x14];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u8  pad2A[0xE];
} Thing;

typedef struct Arg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Arg;

typedef struct Node {
    u32 *unk0;
    u8 pad04[0x1C];
} Node;

extern Thing *D_800EC410[];
extern Node *D_800B4E24;

s32 func_80141DB8(Arg *arg0) {
    Thing *thing;
    s16 idx;

    thing = D_800EC410[0x2085] + arg0->unk4;
    thing->unk24 = thing->unk00;
    thing->unk26 = thing->unk02;
    thing->unk28 = thing->unk04;
    arg0->unk2 = 4;
    arg0->unk6 = 0;
    arg0->unkA = 0;
    idx = thing->unk0E;
    if (idx >= 0) {
        *D_800B4E24[idx].unk0 |= 0x2000;
    }
    return 0;
}
