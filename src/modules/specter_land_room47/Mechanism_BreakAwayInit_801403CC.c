#include "ctx.h"

typedef struct Unk801403CC {
    s16 unk0;
    s16 state;                          // Mechanism.state
    s16 unk4;
    s16 unk6;
} Unk801403CC;

s32 Mechanism_BreakAwayInit_801403CC(Unk801403CC *e) {
    e->state = 0;
    e->unk6 = 0;
    return 0;
}
