#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state: 0 waiting for count > threshold with playerMode 8, 1 waiting for playerMode 0, 2 done
    s16 unk4;
    s16 unk6;
    s16 countEntry;                     // spawn entry whose count is tested
    s16 threshold;                      // count that must be exceeded
    s16 unkC;
    s16 target;                         // first spawn entry triggered
    s16 target2;                        // second spawn entry triggered
} Actor;

extern Game D_800EC410_game;
extern void Mechanism_Trigger_8008FD10(s32, Actor *);

s32 Mechanism_TriggerOnCountInit_80142C10(Actor *self) {
    Mechanism *base;
    s32 off;

    base = D_800EC410_game.mechanisms;
    off = self->countEntry * sizeof(Mechanism);
    if (((Mechanism *)((u8 *)base + off))->unk16 > self->threshold) {
        Mechanism_Trigger_8008FD10(self->target, self);
        Mechanism_Trigger_8008FD10(self->target2, self);
        self->state = 2;
    } else {
        self->state = 0;
    }

    return 0;
}
