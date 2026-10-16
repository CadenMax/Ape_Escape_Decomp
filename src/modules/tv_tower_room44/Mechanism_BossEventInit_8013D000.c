#include "ctx.h"

typedef struct Unk8013D000 {
    s16 type;                           // Mechanism.type
    s16 state;                          // Mechanism.state (initial value from unk8)
    s16 roomObj;                        // Mechanism.roomObj
    s16 unk6; // 0x06
    u16 unk8; // 0x08
} Unk8013D000;

s32 Mechanism_BossEventInit_8013D000(Unk8013D000 *ev) {
    ev->unk6 = 0;
    ev->state = ev->unk8;
    return 0;
}
