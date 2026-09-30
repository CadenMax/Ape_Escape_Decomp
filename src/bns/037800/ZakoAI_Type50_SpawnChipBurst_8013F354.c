#include "ctx.h"
#include "zako.h"

extern u16 D_800AE9D0_rand1;
extern void func_800A3820(void *, int, int);
extern void ZakoAI_Type4E_SpawnChipBurst_8013E068(SVECTOR *, s16);

void ZakoAI_Type50_SpawnChipBurst_8013F354(Zako *z, Zako *body) {
    SVECTOR pos;
    SVECTOR tmp;

    func_800A3820(&tmp, 0, 8);
    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    tmp.vx = ((u16)z->posX + (D_800AE9D0_rand1 >> 8)) - 0x80;
    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    tmp.vy = ((u16)z->posY - (D_800AE9D0_rand1 >> 8)) - 0x40;
    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    tmp.vz = ((u16)z->posZ + (D_800AE9D0_rand1 >> 8)) - 0x80;
    pos = tmp;
    ZakoAI_Type4E_SpawnChipBurst_8013E068(&pos, (s16)body->posY);
}
