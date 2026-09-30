#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Arg;

extern Game D_800EC410_game;
extern void EventCam_Start_8004D3BC(s32);

s32 Gimmick_CamOnTriggerUpdate_8013EF7C(Arg *arg0) {
    s32 temp;
    SpawnEntry *e;

    if (arg0->unk2 == 0) {
        e = (SpawnEntry *)((u8 *)D_800EC410_game.spawnEntries + arg0->unk8 * sizeof(SpawnEntry));
        temp = e->state;
        if (temp == 1) {
            arg0->unk2 = temp;
            EventCam_Start_8004D3BC(3);
            arg0->unk6 = 0;
            D_800EC410_game.freezeFlags = 7;
        }
    }
    return 0;
}
