#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    u16 unk14;
} Arg;

extern Game D_800EC410_game;
extern s16 D_80141B3C_countLiftSe;

s32 Gimmick_CountLiftInit_80140048(Arg *arg0) {
    RoomObj *sp;
    SpawnEntry *sp2;
    s32 idx;

    sp = &D_800EC410_game.roomObjs[arg0->unk4];
    sp->phase = 0;
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    arg0->unk12 = 0;
    D_80141B3C_countLiftSe = -1;
    arg0->unk14 = sp->y;
    idx = arg0->unk8;
    if (idx >= 0) {
        sp2 = &D_800EC410_game.spawnEntries[idx];
        sp2->unk6 = arg0->unkA;
    }
    return 0;
}
