#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern s32 Save_ProgressByte_8009648C(s32);

s32 Mechanism_StoryStateInit_80142F40(Mechanism *e) {
    RoomObj *obj;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->flags |= 0x8000;

    if (Save_ProgressByte_8009648C(0xD) == 5) {
        e->state = 0;
    } else {
        e->state = 3;
    }

    return 0;
}
