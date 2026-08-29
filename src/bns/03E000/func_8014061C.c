#include "ctx.h"

typedef struct Slot {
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
    s16 unk14;
    s16 unk16;
} Slot;

typedef struct Obj {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    u8 pad[0x38 - 0x10];
} Obj;

typedef struct Model {
    u8 pad[0x16];
    u16 unk16;
    u8 pad2[0x20 - 0x18];
} Model;

typedef struct Big {
    u8 pad0[0x8214];
    Obj *unk8214;
    u8 pad1[0x10];
    Slot *unk8228;
} Big;

extern s32 D_800EC2CC;
extern Big D_800EC410;
extern Model *D_800B4E24;

s32 func_8014061C(Slot *arg0) {
    Slot *slot;
    Obj *obj;
    s32 idx;
    s32 idx2;

    if (arg0->unk2 == 0 && arg0->unk8 < D_800EC2CC) {
        idx = arg0->unkA;
        arg0->unk2 = 1;
        if (idx >= 0) {
            slot = &D_800EC410.unk8228[idx];
            obj = &D_800EC410.unk8214[slot->unk4];
            if (slot->unk2 == 1) {
                slot->unk2 = 2;
                idx2 = obj->unkE;
                if (idx2 >= 0) {
                    D_800B4E24[idx2].unk16 = 0xFFFF;
                }
            }
        }
    }
    return 0;
}
