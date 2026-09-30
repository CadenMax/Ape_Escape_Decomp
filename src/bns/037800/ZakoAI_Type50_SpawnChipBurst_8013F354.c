#include "ctx.h"
#include "zako.h"

extern u16 D_800AE9D0_rand1;
extern void func_800A3820(void *, int, int);
extern void ZakoAI_Type4E_SpawnChipBurst_8013E068(SVECTOR *, s16);

void ZakoAI_Type50_SpawnChipBurst_8013F354(Zako *a, Zako *b) {
    SVECTOR sp10;
    SVECTOR sp18;

    func_800A3820(&sp18, 0, 8);
    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    sp18.vx = ((u16)a->posX + (D_800AE9D0_rand1 >> 8)) - 0x80;
    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    sp18.vy = ((u16)a->posY - (D_800AE9D0_rand1 >> 8)) - 0x40;
    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    sp18.vz = ((u16)a->posZ + (D_800AE9D0_rand1 >> 8)) - 0x80;
    sp10 = sp18;
    ZakoAI_Type4E_SpawnChipBurst_8013E068(&sp10, (s16)b->posY);
}
