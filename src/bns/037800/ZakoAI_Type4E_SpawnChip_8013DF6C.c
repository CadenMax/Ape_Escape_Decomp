#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    s16 unk2;
    SVECTOR unk4;
    SVECTOR unkC;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
} Entry;

extern Entry D_80142860_type4EChips[64];
extern u16 D_800AE9D0_rand1;

void ZakoAI_Type4E_SpawnChip_8013DF6C(SVECTOR *arg0, SVECTOR *arg1, s16 arg2) {
    Entry *e;
    s32 i;

    i = 0;
    e = D_80142860_type4EChips;
    while (i < 64) {
        if (e->unk0 == 0) {
            e->unk0 = 1;
            e->unk4 = *arg0;
            e->unkC = *arg1;
            e->unk1 = 0;
            e->unk2 = arg2;
            e->unk14 = 0;
            e->unk16 = 0;
            e->unk18 = 0;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            e->unk1C = D_800AE9D0_rand1 >> 8;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            e->unk1E = D_800AE9D0_rand1 >> 8;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            e->unk20 = D_800AE9D0_rand1 >> 8;
            return;
        }
        i++;
        e++;
    }
}
