#include "ctx.h"

typedef struct Blob8 {
    u8 unk0[8];
} Blob8;

typedef struct Entry {
    Blob8 unk0;
    s32 unk8;
    u8 unkC;
    u8 unkD;
    s16 unkE;
} Entry;

extern Entry D_801451D8_zaps[];
extern u8 D_801452D8_nextZap;
extern u16 D_800AE9D0_rand1;

void SpecterLand_Boss2_SpawnZap_8013E4D0(Blob8 *arg0, s32 arg1) {
    Entry *e;
    u32 rnd;

    e = &D_801451D8_zaps[D_801452D8_nextZap];
    e->unkC = 7;
    e->unkD = 1;
    e->unk0 = *arg0;
    e->unk8 = arg1;
    rnd = D_800AE9D0_rand1 * 5 + 1;
    D_800AE9D0_rand1 = rnd;
    e->unkE = (rnd >> 4) & 0xFF0;
    D_801452D8_nextZap = (D_801452D8_nextZap + 1) % 16;
}
