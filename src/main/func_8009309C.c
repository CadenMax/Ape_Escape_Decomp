#include "ctx.h"
#include "game.h"

typedef struct SpawnEntry {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} Slot8009309C;

typedef struct Arg8009309C {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Arg8009309C;

extern Game D_800EC410;
extern void EventCam_Start_8004D3BC(s32);

s32 func_8009309C(Arg8009309C *arg0) {
    s16 idx;
    Slot8009309C *p;

    idx = arg0->unk8;
    if (idx < 0) {
        return 0;
    }
    switch (arg0->unk2) {
    case 0:
        p = &D_800EC410.spawnEntries[idx];
        if ((p->unk16 >= arg0->unkA) && (D_800EC410.unk8158 == 8)) {
            arg0->unk2 = 1;
        }
        break;
    case 1:
        if (D_800EC410.unk8158 == 0) {
            EventCam_Start_8004D3BC(arg0->unkC - 1);
            D_800EC410.unk8100 = 7;
            arg0->unk2 = 2;
        }
        break;
    case 2:
        break;
    }
    return 0;
}
