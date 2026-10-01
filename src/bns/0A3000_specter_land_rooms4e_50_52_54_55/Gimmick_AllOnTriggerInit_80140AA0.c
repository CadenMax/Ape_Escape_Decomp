#include "ctx.h"

typedef struct Unk80140AA0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} Unk80140AA0;

extern void Gimmick_Trigger_8008FD10(s16 arg0, Unk80140AA0 *arg1);

s32 Gimmick_AllOnTriggerInit_80140AA0(Unk80140AA0 *self) {
    if (self->unkA == 0) {
        self->unk2 = 0;
    } else {
        Gimmick_Trigger_8008FD10(self->unkC, self);
        self->unk2 = 1;
    }
    return 0;
}
