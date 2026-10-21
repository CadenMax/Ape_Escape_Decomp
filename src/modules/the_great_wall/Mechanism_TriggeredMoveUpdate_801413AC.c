#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

extern s32 Sound_PlayLooped_800879B8(s32, s32);
extern s32 Sound_StopSE_80088144(s32, s32);

s32 Mechanism_TriggeredMoveUpdate_801413AC(Mechanism *se) {
    RoomObj *obj;
    s16 state;

    obj = &D_800EC410_game.roomObjs[se->roomObj];
    state = se->state;
    if (state == 1) {
        if (obj->unk32 == state) {
            se->unk8 = Sound_PlayLooped_800879B8(0, 0x7C);
        }

        if (obj->unk32 >= (se->unkC * 2) + 1) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            se->state = 2;
            Sound_StopSE_80088144(0x7C, se->unk8);
        }
    }

    return 0;
}
