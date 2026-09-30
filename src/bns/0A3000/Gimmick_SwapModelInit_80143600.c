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
} Actor;

extern Game D_800EC410_game;
extern u8 *D_800B4E24_roomModels;
extern s32 Save_ProgressByte_8009648C(s32);
extern void RoomModel_BindFromTable_80015CE8(void *, s32);

s32 Gimmick_SwapModelInit_80143600(Actor *arg0) {
    SpawnEntry *p;

    p = &D_800EC410_game.spawnEntries[arg0->unk8];
    if (p->state == 1 || Save_ProgressByte_8009648C(0xD) == 5) {
        arg0->unk2 = 2;
        RoomModel_BindFromTable_80015CE8(D_800B4E24_roomModels + (arg0->unkC << 5), arg0->unkE);
    } else {
        arg0->unk2 = 0;
    }
    return 0;
}
