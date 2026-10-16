#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct WorkArg {
    s16 unk0;
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 unk6;
    s16 bounceEntry;                    // spawn entry whose room object ends the drift: on overlap SE 0xB6 and the platform goes back (-1 = none)
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 endX;                           // x at which the drift restarts: the bounce object's baseX
    s16 unk12;
    u16 moveZ;                          // state 0: z = baseZ - moveZ by the time x reaches endX (random each drift); after a hit: z step per frame (state 2 z += moveZ)
} WorkArg;

extern Game D_800EC410_game;
extern u16 D_800AE9D0_rand1;

s32 Gimmick_DriftPlatformInit_80140E1C(WorkArg *self) {
    RoomObj *ent;
    SpawnEntry *node;
    s32 t;
    s32 v;

    ent = &D_800EC410_game.roomObjs[self->roomObj];
    ent->baseX = ent->x;
    ent->baseY = ent->y;
    ent->baseZ = ent->z;
    self->state = 0;
    self->unk6 = 0;
    if (self->bounceEntry >= 0) {
        node = D_800EC410_game.gimmickEntries + self->bounceEntry;
        ent = &D_800EC410_game.roomObjs[node->roomObj];
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        self->endX = ent->baseX;
        self->unk12 = ent->baseY;
        t = ((s32) (D_800AE9D0_rand1 >> 8) * 0x740) / 256;
        v = t - 0x3A0;
        self->moveZ = v;
        if (v < 0) {
            self->moveZ = t - 0x520;
        } else {
            self->moveZ = t - 0x220;
        }
        self->moveZ += 0x80;
    }
    return 0;
}
