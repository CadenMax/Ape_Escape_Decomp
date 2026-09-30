#include "ctx.h"

extern void Zako_MoveAboveGround_80056400(int a, int b);

// // The local is never set: the zako passes through in a0 from the caller.
void ZakoAI_Type10_KeepAboveGround_8013DD60(void) {
    int a;
    Zako_MoveAboveGround_80056400(a, 0x14);
}
