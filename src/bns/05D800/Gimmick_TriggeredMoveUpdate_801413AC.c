#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

extern s32 Sound_PlayLooped_800879B8(s32, s32);
extern s32 Sound_StopSE_80088144(s32, s32);

s32 Gimmick_TriggeredMoveUpdate_801413AC(SpawnEntry *arg0) {
    RoomObj *slot;
    s16 state;

    slot = &D_800EC410_game.roomObjs[arg0->roomObj];
    state = arg0->state;
    if (state == 1) {
        if (slot->unk32 == state) {
            arg0->unk8 = Sound_PlayLooped_800879B8(0, 0x7C);
        }
        if (slot->unk32 >= (arg0->unkC * 2) + 1) {
            slot->flags = (slot->flags & 0xFFF0) | 1;
            arg0->state = 2;
            Sound_StopSE_80088144(0x7C, arg0->unk8);
        }
    }
    return 0;
}
