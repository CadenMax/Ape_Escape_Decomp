#include "ctx.h"

extern void Zako_MoveAboveGround_80056400(int arg0, int arg1);

// Zako_MoveAboveGround also applies the velocity to the position before the ground clamp
void ZakoAI_Type10_KeepAboveGround_8013F17C(int self) {
    Zako_MoveAboveGround_80056400(self, 0x14);
}
