#include "ctx.h"

typedef struct Entity {
    u8 pad0[6];
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    u8 pad10[8];
    u16 unk18;
    u8 pad1A[0x18];
    s16 unk32;
    s16 unk34;
    s16 unk36;
} Entity;

typedef struct Slot {
    s16 unk0;
    s16 unk2;
    u8 pad4[0x14];
} Slot;

typedef struct Task {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Task;

typedef struct Node {
    u8 pad0[0x16];
    s16 unk16;
    u8 pad18[8];
} Node;

typedef struct Table {
    u8 pad0[0x8214];
    Entity *unk8214;
    u8 pad8218[0x10];
    Slot *unk8228;
} Table;

extern Table D_800EC410;
extern Node *D_800B4E24;

s32 func_80144438(Task *arg0) {
    Entity *ent;
    Slot *slot;
    s32 idx;

    ent = &D_800EC410.unk8214[arg0->unk4];
    slot = &D_800EC410.unk8228[arg0->unk8];
    if (slot->unk2 == 1) {
        arg0->unk2 = 2;
    } else {
        idx = ent->unkE;
        ent->unk18 |= 0x8000;
        if (idx >= 0) {
            D_800B4E24[idx].unk16 = 0;
        }
        arg0->unk2 = 0;
        arg0->unk6 = 0;
        ent->unk32 = ent->unk6;
        ent->unk34 = ent->unk8;
        ent->unk36 = ent->unkA;
    }
    return 0;
}
