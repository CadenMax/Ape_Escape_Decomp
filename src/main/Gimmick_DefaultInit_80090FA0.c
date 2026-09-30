#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

s32 Gimmick_DefaultInit_80090FA0(void *arg0) {
    s16 *arg0s = (s16 *) arg0;
    RoomObj *entry;
    s16 idx;

    idx = arg0s[2];
    entry = &D_800EC410_game.roomObjs[idx];
    entry->flags = (entry->flags & 0xFFF0) | 1;
    arg0s[1] = 0;
    arg0s[3] = 0;
    return 0;
}
