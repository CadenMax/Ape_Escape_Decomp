#include "ctx.h"

typedef struct Thing {
    s8 unk0[0x22C];
    volatile s8 unk22C;
    volatile s8 unk22D;
} Thing;

void Banana_DancerClearArmStates_8010269C(Thing *p) {
    s32 i;

    for (i = 0; i < 2; i++) {
        p->unk22C = 0;
        p->unk22D = 0;
        p = (Thing *)((s8 *)p + 0xB);
    }
}
