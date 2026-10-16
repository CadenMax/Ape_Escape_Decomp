#include "ctx.h"

typedef struct Unk80143524 {
    s16 unk0; // 0x00
    s16 state;                          // 0x02 Mechanism.state
    s16 unk4; // 0x04
    s16 timer;                          // ramp frame counter (Mechanism_SpinStartUpdate counts it up to unkA)
} Unk80143524;

s32 Mechanism_SpinStartInit_80143524(Unk80143524 *self) {
    self->state = 0;
    self->timer = 0;
    return 0;
}
