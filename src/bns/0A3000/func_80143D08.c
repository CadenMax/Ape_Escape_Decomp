#include "ctx.h"
#include "game.h"

typedef struct SpawnEntry {
    s16 unk0;
    s16 unk2;
    s8 pad4[0x14];
} Entry;

typedef struct Actor {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Actor;

extern Game D_800EC410;
extern void EventCam_Start_8004D3BC(s32, Actor *);

s32 func_80143D08(Actor *arg0) {
    Entry *e;

    if (arg0->unk2 == 0) {
        e = D_800EC410.spawnEntries;
        e += arg0->unk8;
        if (e->unk2 == 1) {
            arg0->unk2 = 1;
            EventCam_Start_8004D3BC(0, arg0);
            D_800EC410.unk8100 = 7;
        }
    }
    return 0;
}
