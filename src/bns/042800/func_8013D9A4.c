#include "ctx.h"
#include "game.h"

typedef struct SpawnEntry {
    s16 unk0;
    s16 unk2;
    u8 pad4[0x14];
} SubEntry;

typedef struct Ent {
    s16 unk0;
    s16 unk2;
    u8 pad4[4];
    s16 unk8;
    s16 unkA;
} Ent;

extern Game D_800EC410;
extern void EventCam_Start_8004D3BC(s32, Ent *);

s32 func_8013D9A4(Ent *arg0) {
    s16 temp_a0;
    s32 temp_v1;
    s32 idx;
    SubEntry *p;

    temp_a0 = arg0->unk8;
    if (temp_a0 < 0) {
        return 0;
    }
    if (arg0->unk2 != 0) {
        return 0;
    }
    p = D_800EC410.spawnEntries;
    idx = temp_a0 * 24;
    p = (SubEntry *)((u8 *)p + idx);
    temp_v1 = p->unk2;
    if (temp_v1 == 1) {
        arg0->unk2 = temp_v1;
        EventCam_Start_8004D3BC(arg0->unkA - 1, arg0);
        D_800EC410.unk8100 = 3;
    }
    return 0;
}
