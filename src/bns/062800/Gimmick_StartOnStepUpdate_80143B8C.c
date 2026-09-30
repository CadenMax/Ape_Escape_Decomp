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

s32 Gimmick_StartOnStepUpdate_80143B8C(Arg *arg0) {
    s16 idx;
    RoomObj *e;

    idx = arg0->unk4;
    e = D_800EC410_game.roomObjs + idx;
    if ((arg0->unk2 == 0) && (D_800EC2F8_playerFloorObj == idx)) {
        e->flags = (e->flags & 0xFFF0) | 2;
        arg0->unk2 = 1;
    }
    return 0;
}
