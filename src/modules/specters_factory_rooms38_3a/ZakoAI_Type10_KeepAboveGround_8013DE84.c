#include "ctx.h"

extern void Zako_MoveAboveGround_80056400(int arg0, int arg1);

void ZakoAI_Type10_KeepAboveGround_8013DE84(int z) {
    Zako_MoveAboveGround_80056400(z, 0x14); // also adds the velocity to the position
}
