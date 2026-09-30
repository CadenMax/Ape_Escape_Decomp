#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern s16 D_800AFB02_barrierFlag;
extern Game D_800EC410_game;
extern s16 Sound_PlayLooped_800879B8(s32, s32);

s32 Gimmick_FlagZapBarrierInit_8014247C(SpawnEntry *arg0) {
    s32 mode;
    RoomObj *e;

    mode = D_800AFB02_barrierFlag;
    if (mode == 1) {
        arg0->state = mode;
        e = &D_800EC410_game.roomObjs[arg0->roomObj];
        e->flags |= 0x8000;
    } else {
        arg0->state = 0;
        arg0->count = Sound_PlayLooped_800879B8(1, 0x66);
    }
    arg0->unk6 = 0;
    return 0;
}
