#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ent {
    s16 unk0;
    s16 unk2;
    u8 pad4[4];
    s16 unk8;
    s16 unkA;
} Ent;

extern Game D_800EC410_game;
extern void EventCam_Start_8004D3BC(s32, Ent *);

s32 Gimmick_CamOnTriggerUpdate_8013D9A4(Ent *arg0) {
    s16 temp_a0;
    s32 temp_v1;
    s32 idx;
    SpawnEntry *p;

    temp_a0 = arg0->unk8;
    if (temp_a0 < 0) {
        return 0;
    }
    if (arg0->unk2 != 0) {
        return 0;
    }
    p = D_800EC410_game.spawnEntries;
    idx = temp_a0 * 24;
    p = (SpawnEntry *)((u8 *)p + idx);
    temp_v1 = p->state;
    if (temp_v1 == 1) {
        arg0->unk2 = temp_v1;
        EventCam_Start_8004D3BC(arg0->unkA - 1, arg0);
        D_800EC410_game.freezeFlags = 3;
    }
    return 0;
}
