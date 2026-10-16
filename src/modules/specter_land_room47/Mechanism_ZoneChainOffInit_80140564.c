#include "ctx.h"

typedef struct Unk80140564 {
    s16 unk0;
    s16 state;                          // Mechanism.state
    s16 unk4;
    s16 unk6;
} Unk80140564;

s32 Mechanism_ZoneChainOffInit_80140564(Unk80140564 *e) {
    e->state = 0;
    e->unk6 = 0;
    return 0;
}
