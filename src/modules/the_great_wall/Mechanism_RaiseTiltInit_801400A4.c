#include "ctx.h"

typedef struct Unk801400A4 {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 unk4;
    s16 angle;                          // tilt, 0 .. 0x4AA; the z rotation is angle * angleScale
} Unk801400A4;

s32 Mechanism_RaiseTiltInit_801400A4(Unk801400A4 *self) {
    self->state = 4;
    self->angle = 0;
    return 0;
}
