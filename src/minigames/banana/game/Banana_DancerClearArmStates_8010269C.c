#include "ctx.h"

typedef struct Thing {
    s8 unk0[0x22C];
    volatile s8 prev;                   // arm input prev state (Ent1.prev)
    volatile s8 state;                  // arm input state (Ent1.state)
} Thing;

void Banana_DancerClearArmStates_8010269C(Thing *p) {
    s32 i;

    for (i = 0; i < 2; i++) {
        p->prev = 0;
        p->state = 0;
        p = (Thing *)((s8 *)p + 0xB);
    }
}
