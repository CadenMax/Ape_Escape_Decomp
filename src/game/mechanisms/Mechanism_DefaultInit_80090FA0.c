#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

s32 Mechanism_DefaultInit_80090FA0(void *entry) {
    s16 *arg0s = (s16 *) entry;
    RoomObj *obj;
    s16 idx;

    idx = arg0s[2];
    obj = &D_800EC410_game.roomObjs[idx];
    obj->flags = (obj->flags & 0xFFF0) | 1;
    arg0s[1] = 0;
    arg0s[3] = 0;
    return 0;
}
