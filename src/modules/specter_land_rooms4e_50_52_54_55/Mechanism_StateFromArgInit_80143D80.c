#include "ctx.h"

typedef struct Unk80143D80 {
    s16 unk0; // 0x00
    s16 state;                          // 0x02 Mechanism.state
    s16 unk4; // 0x04
    s16 unk6; // 0x06
    u16 startState;                     // the state the entry starts in
} Unk80143D80;

// Room 0x55's last table entry lies at 0x80144574, the last words of the module file.
s32 Mechanism_StateFromArgInit_80143D80(Unk80143D80 *self) {
    self->unk6 = 0;
    self->state = self->startState;
    return 0;
}
