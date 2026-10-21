#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern s16 D_800AFB02_barrierFlag;
extern Game D_800EC410_game;
extern s16 Sound_PlayLooped_800879B8(s32, s32);

s32 Mechanism_FlagZapBarrierInit_8014247C(Mechanism *e) {
    s32 mode;
    RoomObj *obj;

    mode = D_800AFB02_barrierFlag;
    if (mode == 1) {
        e->state = mode;
        obj = &D_800EC410_game.roomObjs[e->roomObj];
        obj->flags |= 0x8000;
    } else {
        e->state = 0;
        e->unk16 = Sound_PlayLooped_800879B8(1, 0x66);
    }

    e->unk6 = 0;
    return 0;
}
