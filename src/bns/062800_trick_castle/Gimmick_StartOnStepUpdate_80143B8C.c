#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Arg;

extern Game D_800EC410_game;
extern s16 D_800EC2F8_playerFloorObj;

s32 Gimmick_StartOnStepUpdate_80143B8C(Arg *self) {
    s16 idx;
    RoomObj *obj;

    idx = self->unk4;
    obj = D_800EC410_game.roomObjs + idx;
    if ((self->unk2 == 0) && (D_800EC2F8_playerFloorObj == idx)) {
        obj->flags = (obj->flags & 0xFFF0) | 2;
        self->unk2 = 1;
    }
    return 0;
}
