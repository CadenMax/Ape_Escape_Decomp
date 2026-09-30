#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern s32 Save_ProgressByte_8009648C(s32);

s32 Gimmick_StoryStateInit_80142F40(SpawnEntry *arg0) {
    RoomObj *entry;

    entry = &D_800EC410_game.roomObjs[arg0->roomObj];
    entry->flags |= 0x8000;
    if (Save_ProgressByte_8009648C(0xD) == 5) {
        arg0->state = 0;
    } else {
        arg0->state = 3;
    }
    return 0;
}
