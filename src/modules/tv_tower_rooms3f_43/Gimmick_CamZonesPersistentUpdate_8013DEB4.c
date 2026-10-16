#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct UnkB {
    u8 unk00[0x16];
    s16 count;                          // 0x16 SpawnEntry.unk16
} UnkB;

typedef struct Actor {
    u8 unk00[2];
    s16 state;                          // 0x02 SpawnEntry.state: 0 waiting, 1 count reached, 2 done
    u8 unk04[4];
    s16 watchEntry;                     // spawn entry whose count is compared with threshold
    s16 threshold;                      // count at which the camera zones are made persistent
} Actor;

extern Game D_800EC410_game;
extern void Camera_SetAllZonesPersistent_8004BD2C(void);

s32 Gimmick_CamZonesPersistentUpdate_8013DEB4(Actor *p) {
    UnkB *e;

    switch (p->state) {
    case 0:
        e = (UnkB *)((u8 *)D_800EC410_game.gimmickEntries + p->watchEntry * 0x18);
        if (e->count >= p->threshold) {
            if (D_800EC410_game.playerMode == 8) {
                p->state = 1;
            }
        }
        break;
    case 1:
        if (D_800EC410_game.playerMode == 0) {
            p->state = 2;
            Camera_SetAllZonesPersistent_8004BD2C();
        }
        break;
    case 2:
        break;
    }
    return 0;
}
