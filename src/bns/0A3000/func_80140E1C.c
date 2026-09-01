#include "ctx.h"

typedef struct Entity38 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u8  pad8[0x1C];
    s16 unk24;
    s16 unk26;
    s16 unk28;
    u8  pad2A[0xE];
} Entity38;

typedef struct Node18 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8  pad6[0x12];
} Node18;

typedef struct WorkArg {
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
    u16 unk14;
} WorkArg;

typedef struct GlobalBlob {
    u8 pad0[0x8214];
    Entity38 *unk8214;
    u8 pad8218[0x10];
    Node18 *unk8228;
} GlobalBlob;

extern GlobalBlob D_800EC410;
extern u16 D_800AE9D0;

s32 func_80140E1C(WorkArg *arg0) {
    Entity38 *ent;
    Node18 *node;
    s32 t;
    s32 v;

    ent = &D_800EC410.unk8214[arg0->unk4];
    ent->unk24 = ent->unk0;
    ent->unk26 = ent->unk2;
    ent->unk28 = ent->unk4;
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    if (arg0->unk8 >= 0) {
        node = D_800EC410.unk8228 + arg0->unk8;
        ent = &D_800EC410.unk8214[node->unk4];
        D_800AE9D0 = D_800AE9D0 * 5 + 1;
        arg0->unk10 = ent->unk24;
        arg0->unk12 = ent->unk26;
        t = ((s32) (D_800AE9D0 >> 8) * 0x740) / 256;
        v = t - 0x3A0;
        arg0->unk14 = v;
        if (v < 0) {
            arg0->unk14 = t - 0x520;
        } else {
            arg0->unk14 = t - 0x220;
        }
        arg0->unk14 += 0x80;
    }
    return 0;
}
