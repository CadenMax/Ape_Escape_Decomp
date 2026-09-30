#include "ctx.h"

typedef struct {
    s32 *unk0;
    s32 unk4;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    u8 unk18;
    u8 unk19;
    s16 unk1A;
} Struct800BB900;

extern Struct800BB900 D_800BB900_zigzags[];
extern u8 D_800B213C_zigzagNext;
extern u16 D_800AE9D0_rand1;
extern s32 D_800B2134_zigzagTemplates[];

void Effect_SpawnZigzag_80070BD0(s32 arg0, u8 arg1, s32 arg2, s32 scale) {
    Struct800BB900 *p;

    p = &D_800BB900_zigzags[D_800B213C_zigzagNext];
    p->unk18 = 7;
    p->unk0 = &D_800B2134_zigzagTemplates[arg2 & 0xFF];
    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    p->unk1A = (D_800AE9D0_rand1 >> 4) & 0xFF0;
    p->unk19 = arg1;
    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    p->unk8 = (((D_800AE9D0_rand1 >> 8) - 0x80) * scale) >> 8;
    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    p->unkA = (-(D_800AE9D0_rand1 >> 8) * scale) >> 8;
    p->unk4 = arg0;
    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    p->unkC = (((D_800AE9D0_rand1 >> 8) - 0x80) * scale) >> 8;
    if (arg2 & 0x100) {
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        p->unk10 = -p->unk8;
        p->unkA = (((D_800AE9D0_rand1 >> 8) - 0x80) * scale) >> 8;
        p->unk14 = -p->unkC;
        p->unk12 = -p->unkA;
    } else {
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        p->unk10 = (((D_800AE9D0_rand1 >> 8) - 0x80) * scale) >> 7;
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        p->unk12 = (((D_800AE9D0_rand1 >> 8) - 0x80) * scale) >> 7;
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        p->unk14 = (((D_800AE9D0_rand1 >> 8) - 0x80) * scale) >> 7;
    }
    D_800B213C_zigzagNext = (D_800B213C_zigzagNext + 1) % 8;
}
