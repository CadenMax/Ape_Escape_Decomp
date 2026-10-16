#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Thing {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose count is compared with threshold
    s16 threshold;                      // count at which the camera zones are made persistent
} Thing;

typedef struct Entry {
    s8 unk0[0x16];
    s16 count;                          // 0x16 SpawnEntry.unk16
} Entry;

extern Game D_800EC410_game;

extern s32 Camera_SetAllZonesPersistent_8004BD2C(s32, Thing *);

s32 Gimmick_CamZonesPersistentInit_8013DE4C(Thing *g) {
    s32 slot;
    s32 cond;
    Entry *p;

    slot = g->watchEntry;
    p = (Entry *)((s8 *)D_800EC410_game.gimmickEntries + slot * 0x18);
    cond = p->count < g->threshold;
    g->state = 0;
    if (!cond) {
        g->state = 2;
        Camera_SetAllZonesPersistent_8004BD2C(slot, g);
    }
    return 0;
}
