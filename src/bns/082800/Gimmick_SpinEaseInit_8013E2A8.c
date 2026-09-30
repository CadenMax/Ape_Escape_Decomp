#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} Actor;

extern Game D_800EC410_game;
extern s16 Sound_PlayLooped_800879B8(s32, s32);

s32 Gimmick_SpinEaseInit_8013E2A8(Actor *arg0) {
    SpawnEntry *e = &D_800EC410_game.spawnEntries[arg0->unk8];
    RoomObj *f;

    if (e->state != 0) {
        arg0->unk2 = 2;
        f = &D_800EC410_game.roomObjs[arg0->unk4];
        f->unk2A = arg0->unkA;
        f = &D_800EC410_game.roomObjs[arg0->unk4 + 1];
        f->unk2A = arg0->unkA;
    } else {
        arg0->unk2 = 0;
        f = &D_800EC410_game.roomObjs[arg0->unk4];
        arg0->unk14 = f->unk2A;
        arg0->unk16 = D_800EC410_game.roomObjs[arg0->unk4 + 1].unk2A;
        arg0->unk12 = Sound_PlayLooped_800879B8(0, 0xB4);
    }
    arg0->unk6 = 0;
    return 0;
}
