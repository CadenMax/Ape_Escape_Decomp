#include "ctx.h"
#include "zako.h"

extern void func_800A3820(void *, int, int);
extern void ZakoAI_Type4E_SpawnChip_8013DF6C(SVECTOR *, SVECTOR *, s16);
extern u16 D_800AE9D0_rand1;

void ZakoAI_Type50_DropChip_8013F1F8(Zako *arg0, Zako *arg1) {
    SVECTOR sp10;
    SVECTOR sp18;
    SVECTOR sp20;

    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    if (((D_800AE9D0_rand1 >> 8) & 3) == 0) {
        func_800A3820(&sp18, 0, 8);
        sp18.vx = (s16)arg0->posX;
        sp18.vy = (s16)arg0->posY;
        sp18.vz = (s16)arg0->posZ;
        sp10 = sp18;
        func_800A3820(&sp20, 0, 8);
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        sp20.vx = ((D_800AE9D0_rand1 >> 8) & 0xF) - 7;
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        sp20.vy = ((D_800AE9D0_rand1 >> 8) & 0x1F) - 0x10;
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        sp20.vz = ((D_800AE9D0_rand1 >> 8) & 0xF) - 7;
        sp18 = sp20;
        ZakoAI_Type4E_SpawnChip_8013DF6C(&sp10, &sp18, (s16)arg1->posY);
    }
}
