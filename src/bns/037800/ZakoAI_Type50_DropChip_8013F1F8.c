#include "ctx.h"
#include "zako.h"

extern void func_800A3820(void *, int, int);
extern void ZakoAI_Type4E_SpawnChip_8013DF6C(SVECTOR *, SVECTOR *, s16);
extern u16 D_800AE9D0_rand1;

void ZakoAI_Type50_DropChip_8013F1F8(Zako *z, Zako *body) {
    SVECTOR pos;
    SVECTOR tmp;
    SVECTOR vel;

    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    if (((D_800AE9D0_rand1 >> 8) & 3) == 0) {
        func_800A3820(&tmp, 0, 8);
        tmp.vx = (s16)z->posX;
        tmp.vy = (s16)z->posY;
        tmp.vz = (s16)z->posZ;
        pos = tmp;
        func_800A3820(&vel, 0, 8);
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        vel.vx = ((D_800AE9D0_rand1 >> 8) & 0xF) - 7;
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        vel.vy = ((D_800AE9D0_rand1 >> 8) & 0x1F) - 0x10;
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        vel.vz = ((D_800AE9D0_rand1 >> 8) & 0xF) - 7;
        tmp = vel;
        ZakoAI_Type4E_SpawnChip_8013DF6C(&pos, &tmp, (s16)body->posY);
    }
}
