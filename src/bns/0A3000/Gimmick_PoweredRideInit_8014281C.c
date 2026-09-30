#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Arg;

extern Game D_800EC410;
extern s16 D_800AFB04;
extern RoomModel *D_800B4E24;

s32 Gimmick_PoweredRideInit_8014281C(Arg *arg0) {
    RoomObj *a;
    RoomObj *b;
    SpawnEntry *c;
    s32 temp;
    s32 idx;

    a = &D_800EC410.roomObjs[arg0->unk4];
    a->flags = (a->flags & 0xFFF0) | 1;
    c = &D_800EC410.spawnEntries[arg0->unk8];
    temp = c->state;
    if (temp == 1) {
        arg0->unk2 = 3;
        D_800AFB04 = temp;
        c = &D_800EC410.spawnEntries[arg0->unk10];
        b = &D_800EC410.roomObjs[c->roomObj];
        idx = b->model;
        b->flags |= 0x8000;
        if (idx >= 0) {
            D_800B4E24[idx].areaMask = 0;
        }
    } else {
        arg0->unk2 = 0;
        D_800AFB04 = 0;
    }
    arg0->unk6 = 0;
    return 0;
}
