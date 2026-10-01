#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg8014205C {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} Arg8014205C;

extern Game D_800EC410_game;
extern void EventCam_Start_8004D3BC(s32, Arg8014205C *, s32);

s32 Gimmick_RunOnTriggerUpdate_8014205C(Arg8014205C *self) {
    RoomObj *obj;
    SpawnEntry *e;
    int state;

    obj = &D_800EC410_game.roomObjs[self->unk4];
    switch (self->unk2) {
    case 0:
        e = &D_800EC410_game.spawnEntries[self->unk8];
        state = e->state;
        if (state == 1) {
            self->unk2 = state;
            obj->flags = (obj->flags & 0xFFF0) | 2;
            EventCam_Start_8004D3BC(0, self, 1);
            D_800EC410_game.freezeFlags = 7;
        }
        break;
    case 1:
        if (obj->unk32 >= self->unkC * 2) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            self->unk2 = 2;
        }
        break;
    case 2:
        break;
    }
    return 0;
}
