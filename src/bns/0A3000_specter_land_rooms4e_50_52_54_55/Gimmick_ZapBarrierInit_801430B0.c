#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Entity801430B0 {
    s16 unk0;
    s16 state;                          // 0x02 SpawnEntry.state; 2 when the watched entry is already 1, else 0
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose state 1 turns the barrier off (state 2 at init, fade in Update)
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 loopSE;                         // handle of loop SE 0x66 (the SpawnEntry.unk16 slot)
} Entity801430B0;

extern Game D_800EC410_game;
extern s16 Sound_PlayLooped_800879B8(s32 arg0, s32 arg1);

s32 Gimmick_ZapBarrierInit_801430B0(Entity801430B0 *self) {
    RoomObj *obj;
    SpawnEntry *e;

    obj = &D_800EC410_game.roomObjs[self->roomObj];
    obj->flags |= 0x8000;
    e = &D_800EC410_game.gimmickEntries[self->watchEntry];
    if (e->state == 1) {
        self->state = 2;
    } else {
        self->state = 0;
        self->loopSE = Sound_PlayLooped_800879B8(1, 0x66);
    }
    self->unk6 = 0;
    return 0;
}
