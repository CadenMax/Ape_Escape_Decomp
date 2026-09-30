#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} Arg;

extern Game D_800EC410;
extern s32 D_800EC2C4;
extern void EventCam_Start_8004D3BC(s32);

s32 Gimmick_EnableOnCrossXUpdate_80142EA0(Arg *arg0) {
    s32 temp;
    SpawnEntry *e;

    if ((arg0->unk2 == 0) && (D_800EC2C4 > 0)) {
        temp = arg0->unkA;
        arg0->unk2 = 2;
        arg0->unk6 = 0;
        if (temp > 0) {
            EventCam_Start_8004D3BC(temp - 1);
            D_800EC410.freezeFlags = 5;
        }
        e = D_800EC410.spawnEntries + arg0->unkC;
        e->state = 0;
    }
    return 0;
}
