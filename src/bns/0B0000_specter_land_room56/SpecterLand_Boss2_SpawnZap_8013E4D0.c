#include "ctx.h"
#include "specterboss2.h"

typedef struct Blob8 {
    u8 unk0[8];
} Blob8;

extern Boss2Zap D_801451D8_zaps[];
extern u8 D_801452D8_nextZap;
extern u16 D_800AE9D0_rand1;

void SpecterLand_Boss2_SpawnZap_8013E4D0(Blob8 *pos, s32 arg1) {
    Boss2Zap *e;
    u32 rnd;

    e = &D_801451D8_zaps[D_801452D8_nextZap];
    e->count = 7;
    e->unkD = 1;
    *(Blob8 *)&e->from = *pos;
    e->to = (SVECTOR *)arg1;
    rnd = D_800AE9D0_rand1 * 5 + 1;
    D_800AE9D0_rand1 = rnd;
    e->seed = (rnd >> 4) & 0xFF0;
    D_801452D8_nextZap = (D_801452D8_nextZap + 1) % 16;
}
