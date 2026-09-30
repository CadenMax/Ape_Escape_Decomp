#include "ctx.h"

typedef struct S2 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 pad[0x14];
    s16 unk20;
    u8 pad2[2];
    s16 unk24;
    s16 unk26;
} S2;

typedef struct S1 {
    S2 *unk0;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u8 unkA;
} S1;

void Items_SetCollider_800837B0(S1 *arg0) {
    arg0->unk0->unk0 = arg0->unk4;
    arg0->unk0->unk4 = arg0->unk6;
    arg0->unk0->unk8 = arg0->unk8;
    arg0->unk0->unk24 = arg0->unkA;
    arg0->unk0->unk26 = 0;
    arg0->unk0->unk20 = 0x80;
}
