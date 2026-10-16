#include "ctx.h"

typedef struct Unk8014483C {
    s32 unk0;
    s32 unk4;
    s16 loopSE;                         // handle of loop SE 0xB1
} Unk8014483C;

extern s16 Sound_PlayLooped_800879B8(s32 arg0, s32 arg1);

s32 Mechanism_LoopSEInit_8014483C(Unk8014483C *self) {
    self->loopSE = Sound_PlayLooped_800879B8(1, 0xB1);
    return 0;
}
