#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 unk00;
    s16 unk02;
    s16 unk04;
    s16 unk06;
    s16 unk08;
    s16 unk0A;
    s16 unk0C;
    s16 unk0E;
    s16 unk10;
} Entity;

extern Game D_800EC410_game;

extern void Mechanism_Trigger_8008FD10(s32 arg0, Entity *arg1);

s32 Mechanism_TriggerOnCountInit_801426B4(Entity *self) {
    Mechanism *counter;

    counter = &D_800EC410_game.mechanisms[self->unk08];
    if (counter->unk16 > self->unk0A) {
        Mechanism_Trigger_8008FD10(self->unk0E, self);
        Mechanism_Trigger_8008FD10(self->unk10, self);
        self->unk02 = 2;
    } else {
        self->unk02 = 0;
    }

    return 0;
}
