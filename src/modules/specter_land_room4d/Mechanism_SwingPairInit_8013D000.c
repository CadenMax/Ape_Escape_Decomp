#include "ctx.h"
#include "game.h"
#include "roomobj.h"

s32 Mechanism_SwingPairInit_8013D000(Mechanism *self) {
    self->state = 4;
    self->unk10 = 0x4E3;
    self->unk6 = 0;
    self->unk14 = 0;
    return 0;
}
