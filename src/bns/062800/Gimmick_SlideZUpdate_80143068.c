#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Anim {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} Anim;

extern Game D_800EC410_game;
extern s16 D_800AFB00_slideZFlag;

// D_800AFB00_slideZFlag (cleared by Gimmicks_ClearSavedStates) carries this across rooms: Gimmick_HideOnFlagInit (room 0x2D) and Gimmick_SpinOnFlagInit (room 0x2E) read it.
s32 Gimmick_SlideZUpdate_80143068(Anim *self) {
    RoomObj *obj;
    SpawnEntry *trigger;
    s32 duration;
    s16 timer;
    s32 state;
    s32 phase;

    obj = &D_800EC410_game.roomObjs[self->unk4];
    phase = self->unk2;
    if (phase != 1) {
        if (phase < 2) {
            if (phase == 0) {
                trigger = &D_800EC410_game.spawnEntries[self->unk8];
                state = trigger->state;
                if (state == 1) {
                    self->unk2 = state;
                    self->unk6 = 0;
                    D_800AFB00_slideZFlag = state;
                }
            }
        }
    } else {
        duration = self->unkA;
        self->unk6 = self->unk6 + 1;
        timer = self->unk6;
        if (duration < timer) {
            self->unk2 = 2;
            self->unk6 = 0;
            obj->z = obj->baseZ + self->unkC;
        } else {
            obj->z = obj->baseZ + (timer * self->unkC) / duration;
        }
    }
    return 0;
}
