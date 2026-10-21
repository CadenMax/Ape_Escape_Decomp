#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Actor;

extern Game D_800EC410_game;
extern void Mechanism_Trigger_8008FD10(s32, Actor *);
extern void EventCam_Start_8004D3BC(s32);

s32 Mechanism_TriggerOnCountUpdate_80142740(Actor *self) {
    Mechanism *counter;
    s16 cam;

    switch (self->unk2) {
    case 0:
        counter = D_800EC410_game.mechanisms + self->unk8;
        if (counter->unk16 > self->unkA) {
            if (D_800EC410_game.playerMode == 8) {
                self->unk2 = 1;
            }
        }
        break;
    case 1:
        if (D_800EC410_game.playerMode == 0) {
            Mechanism_Trigger_8008FD10(self->unkE, self);
            Mechanism_Trigger_8008FD10(self->unk10, self);
            cam = self->unkC;
            if (cam > 0) {
                EventCam_Start_8004D3BC(cam - 1);
            }

            D_800EC410_game.freezeFlags = 7;
            self->unk2 = 2;
        }
        break;
    case 2:
        break;
    }

    return 0;
}
