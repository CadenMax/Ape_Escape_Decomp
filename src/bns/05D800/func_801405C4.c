#include "ctx.h"

typedef struct ObjNode {
    u32 flags;
} ObjNode;

typedef struct Model {
    ObjNode *node;
    u8 pad[0x1C];
} Model;

typedef struct Entity {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    s16 unkC;
    s16 unkE;
    u8 pad10[0x22];
    u16 unk32;
    u16 unk34;
    u16 unk36;
} Entity;

typedef struct Cmd {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Cmd;

typedef struct Big {
    u8 pad0[0x8214];
    Entity *ents;
} Big;

extern Big D_800EC410;
extern Model *D_800B4E24;

s32 func_801405C4(Cmd *arg0) {
    Entity *ent;
    s16 idx;

    ent = &D_800EC410.ents[arg0->unk4];
    idx = ent->unkE;
    if (idx >= 0) {
        D_800B4E24[idx].node->flags |= 0x2000;
    }
    ent->unk32 = ent->unk6;
    ent->unk34 = ent->unk8;
    ent->unk36 = ent->unkA;
    if (arg0->unk8 == 0) {
        arg0->unk2 = 0;
        arg0->unk6 = 0;
    } else {
        arg0->unk2 = 2;
        arg0->unk6 = 0x1000;
    }
    return 0;
}
