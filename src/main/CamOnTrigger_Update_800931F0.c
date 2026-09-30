#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    char unk0[2];
    s16 unk2;
    char unk4[4];
    s16 unk8;
    char unkA[2];
    s16 unkC;
} Arg;

extern Game D_800EC410_game;
extern s16 D_800EC2F8_playerFloorObj;
extern void EventCam_Start_8004D3BC(s32);

s32 CamOnTrigger_Update_800931F0(Arg *arg0) {
    s16 idx;
    s32 state;
    SpawnEntry *p;

    idx = arg0->unk8;
    if (idx < 0) {
        return 0;
    }
    if (arg0->unk2 != 0) {
        return 0;
    }
    p = &D_800EC410_game.spawnEntries[idx];
    state = p->state;
    if (state == 1) {
        EventCam_Start_8004D3BC(arg0->unkC - 1);
        D_800EC410_game.freezeFlags = 7;
        D_800EC2F8_playerFloorObj = -1;
        arg0->unk2 = state;
    }
    return 0;
}
