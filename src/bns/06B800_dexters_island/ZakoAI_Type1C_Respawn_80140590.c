#include "ctx.h"
#include "zako.h"

extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern u16 D_800AE9D0_rand1;

void ZakoAI_Type1C_Respawn_80140590(Zako *ent) {
    u16 temp;
    s32 val;

    ent->state = 1;
    ent->velZ = 0;
    ent->velY = 0;
    ent->velX = 0;
    Zako_WarpToPathPoint_80058658(ent, 0);
    ent->homeY = (u16) ent->posY;
    temp = (D_800AE9D0_rand1 * 5) + 1;
    D_800AE9D0_rand1 = temp;
    val = ent->posY - 0xBB8;
    ent->unk8F = 0;
    ent->pathIdx = 1;
    ent->posY = val - ((temp >> 6) & 0x3FC);
    ent->flags.w = ent->flags.w & ~0x40;
}
