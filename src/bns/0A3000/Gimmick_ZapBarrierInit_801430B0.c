#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Entity801430B0 {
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
} Entity801430B0;

extern Game D_800EC410_game;
extern s16 Sound_PlayLooped_800879B8(s32 arg0, s32 arg1);

s32 Gimmick_ZapBarrierInit_801430B0(Entity801430B0 *arg0) {
    RoomObj *temp;
    SpawnEntry *temp2;

    temp = &D_800EC410_game.roomObjs[arg0->unk4];
    temp->flags |= 0x8000;
    temp2 = &D_800EC410_game.spawnEntries[arg0->unk8];
    if (temp2->state == 1) {
        arg0->unk2 = 2;
    } else {
        arg0->unk2 = 0;
        arg0->unk16 = Sound_PlayLooped_800879B8(1, 0x66);
    }
    arg0->unk6 = 0;
    return 0;
}
