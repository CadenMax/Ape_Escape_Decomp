#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg0 {
    s8 unk00[0x4];
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s8 unk06[0x2];
    s16 cueAt;                          // ride node-counter value at which SE 0x78 plays
} Arg0;

extern Game D_800EC410_game;
extern void Sound_PlaySE_800878D0(s32);

s32 Mechanism_RideCueSE_80141CD4(Arg0 *self) {
    s16 idx;
    RoomObj *e;

    idx = self->roomObj;
    e = &D_800EC410_game.roomObjs[idx];
    if (e->unk32 == self->cueAt) {
        Sound_PlaySE_800878D0(0x78);
    }

    return 0;
}
