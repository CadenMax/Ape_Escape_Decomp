#include "ctx.h"

typedef struct Item {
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
    u16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s32 unk20[6];
} Item;

typedef struct Node {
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
} Node;

typedef struct Unk4E24 {
    s32 *unk0;
    s16 unk4[0xE];
} Unk4E24;

typedef struct UnkEC410 {
    u8 unk0[0x8214];
    Item *items;
    u8 unk8218[0x10];
    Node *nodes;
} UnkEC410;

extern UnkEC410 D_800EC410;
extern Unk4E24 *D_800B4E24;


s32 func_80093F54(Node *arg0) {
    Item *item;

    item = &D_800EC410.items[arg0->unk4];
    if (arg0->unk8 >= 4) {
        item->unk18 |= 0x8000;
    }
    if (item->unkE >= 0) {
        *D_800B4E24[item->unkE].unk0 |= 0x2000;
    }
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    return 0;
}
