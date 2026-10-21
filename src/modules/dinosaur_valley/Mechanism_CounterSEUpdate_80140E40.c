#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);

s32 Mechanism_CounterSEUpdate_80140E40(Mechanism *entry) {
    RoomObj *e;
    s16 id;

    e = &D_800EC410_game.roomObjs[entry->roomObj];
    id = e->unk32;
    if ((id == 1) || (id == 0x3D) || (id == 0xA1) || (id == 0xDD)) {
        Sound_PlaySEAt_80087AF8(0x9C, e);
    }

    return 0;
}
