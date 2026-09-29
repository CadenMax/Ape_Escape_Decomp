#include "ctx.h"

typedef struct Obj {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u8 pad6[8];
    s16 unkE;
    u8 pad10[8];
    u16 unk18;
    u8 pad1A[0x1E];
} Obj;

typedef struct Node {
    u8 pad0[4];
    s16 unk4;
    u8 pad6[4];
    s16 unkA;
    u8 padC[0xC];
} Node;

typedef struct Item {
    u8 pad0[0x16];
    u16 unk16;
    u8 pad18[8];
} Item;

typedef struct Glob {
    u8 pad0[0x8100];
    s32 unk8100;
    u8 pad8104[0x110];
    Obj *unk8214;
    u8 pad8218[0x10];
    Node *unk8228;
} Glob;

typedef struct Arg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
} Arg;

extern Glob D_800EC410;
extern Item *D_800B4E24;

extern void EventCam_Start_8004D3BC(s32);

s32 func_801414A0(Arg *arg0) {
    Obj *obj;
    Node *node;
    s32 idx;

    if (arg0->unk4 < 0) {
        return 0;
    }

    EventCam_Start_8004D3BC(0);

    D_800EC410.unk8100 = 7;
    obj = &D_800EC410.unk8214[arg0->unk4];
    arg0->unk2 = 1;
    if (obj->unkE >= 0) {
        D_800B4E24[obj->unkE].unk16 = 0xFFFF;
    }
    obj->unk18 = (obj->unk18 & 0xFFF0) | 2;
    arg0->unkE = obj->unk0;
    idx = arg0->unkA;
    arg0->unk10 = obj->unk2;
    arg0->unk12 = obj->unk4;
    if (idx >= 0) {
        do {
            node = &D_800EC410.unk8228[idx];
            obj = &D_800EC410.unk8214[node->unk4];
            if (obj->unkE >= 0) {
                D_800B4E24[obj->unkE].unk16 = 0xFFFF;
            }
            idx = node->unkA;
        } while (idx >= 0);
    }
    return 0;
}
