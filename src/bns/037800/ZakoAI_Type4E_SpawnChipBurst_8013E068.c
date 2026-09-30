#include "ctx.h"

typedef struct {
    u8 unk00;
    u8 unk01;
    s16 unk02;
    SVECTOR unk04;
    s16 unk0C;
    s16 unk0E;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
} Particle;

extern u16 D_800AE9D0_rand1;
extern Particle D_80142860_type4EChips[];

void ZakoAI_Type4E_SpawnChipBurst_8013E068(SVECTOR *arg0, s16 arg1) {
    Particle *p;
    s32 i;
    s32 count;
    s32 one;

    count = 20;
    i = 0;
    p = D_80142860_type4EChips;
    one = 1;
    for (; i < 0x40; i++, p++) {
        if (p->unk00 == 0) {
            p->unk00 = one;
            p->unk04 = *arg0;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->unk0C = (s16)(((s32)(D_800AE9D0_rand1 >> 8) - 0x80) / 8);
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->unk0E = (s16)((D_800AE9D0_rand1 >> 10) - 0x34);
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->unk10 = (s16)(((s32)(D_800AE9D0_rand1 >> 8) - 0x80) / 8);
            p->unk01 = 0;
            p->unk02 = arg1;
            p->unk14 = 0;
            p->unk16 = 0;
            p->unk18 = 0;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->unk1C = (s16)((D_800AE9D0_rand1 >> 8) + 0x40);
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->unk1E = (s16)(D_800AE9D0_rand1 >> 8);
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->unk20 = (s16)((D_800AE9D0_rand1 >> 8) + 0x40);
            count--;
            if (count == 0) {
                return;
            }
        }
    }
}
