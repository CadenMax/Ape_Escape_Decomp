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

extern void Gimmick_Trigger_8008FD10(s32, Actor *);
extern void EventCam_Start_8004D3BC(s32);

s32 Gimmick_TriggerOnCountUpdate_80142C9C(Actor *self) {
    SpawnEntry *e;
    s16 cam;

    if (self->unk2 != 1) {
        if (self->unk2 < 2) {
            if (self->unk2 == 0) {
                e = &D_800EC410_game.spawnEntries[self->unk8];
                if (e->count > self->unkA) {
                    if (D_800EC410_game.playerMode == 8) {
                        self->unk2 = 1;
                    }
                }
            }
        }
    } else {
        if (D_800EC410_game.playerMode == 0) {
            Gimmick_Trigger_8008FD10(self->unkE, self);
            Gimmick_Trigger_8008FD10(self->unk10, self);
            cam = self->unkC;
            if (cam > 0) {
                EventCam_Start_8004D3BC(cam - 1);
                D_800EC410_game.freezeFlags = 7;
            }
            self->unk2 = 2;
        }
    }
    return 0;
}
