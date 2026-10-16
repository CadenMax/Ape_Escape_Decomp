#include "ctx.h"

typedef struct Unk80140AF0 {
    s16 unk0;
    s16 state;                          // 0x02 SpawnEntry.state
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 target;                         // spawn entry triggered on each change
} Unk80140AF0;

extern s32 Gimmick_AllListedOn_80140B7C(Unk80140AF0 *arg0);
extern void Gimmick_Trigger_8008FD10(s16 arg0, Unk80140AF0 *arg1);

s32 Gimmick_AllOnTriggerUpdate_80140AF0(Unk80140AF0 *self) {
    switch (self->state) {
    case 0:
        if (Gimmick_AllListedOn_80140B7C(self) != 0) {
            Gimmick_Trigger_8008FD10(self->target, self);
            self->state = 1;
        }
        break;
    case 1:
        if (Gimmick_AllListedOn_80140B7C(self) == 0) {
            Gimmick_Trigger_8008FD10(self->target, self);
            self->state = 0;
        }
        break;
    }
    return 0;
}
