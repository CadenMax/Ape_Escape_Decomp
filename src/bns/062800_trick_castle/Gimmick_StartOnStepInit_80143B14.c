#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
} Arg;

extern Game D_800EC410_game;

s32 Gimmick_StartOnStepInit_80143B14(Arg *self) {
    RoomObj *obj;
    s32 startOn;

    obj = D_800EC410_game.roomObjs + self->unk4;
    startOn = self->unk14;
    if (startOn == 1) {
        obj->flags = (obj->flags & 0xFFF0) | 2;
        self->unk2 = startOn;
    } else {
        obj->flags = (obj->flags & 0xFFF0) | 1;
        self->unk2 = 0;
    }
    return 0;
}
