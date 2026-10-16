#include "ctx.h"

typedef struct Unk80140AA0 {
    s16 unk0;
    s16 state;                          // 0x02 SpawnEntry.state
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;                           // nonzero starts in state 1 with the target triggered (that it holds a saved state is unverified)
    s16 target;                         // spawn entry triggered
} Unk80140AA0;

extern void Gimmick_Trigger_8008FD10(s16 arg0, Unk80140AA0 *arg1);

s32 Gimmick_AllOnTriggerInit_80140AA0(Unk80140AA0 *self) {
    if (self->unkA == 0) {
        self->state = 0;
    } else {
        Gimmick_Trigger_8008FD10(self->target, self);
        self->state = 1;
    }
    return 0;
}
