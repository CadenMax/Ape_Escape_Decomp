#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ u8 pad8[8];
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
} Actor;

extern Game D_800EC410_game;
extern s32 D_80144630_liftLoopSE;

s32 Gimmick_RideRiseInit_8013E704(Actor *arg0) {
    RoomObj *entry;

    entry = D_800EC410_game.roomObjs + arg0->unk4;
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    arg0->unk10 = entry->x;
    arg0->unk12 = entry->y;
    arg0->unk14 = entry->z;
    D_80144630_liftLoopSE = -1;
    entry->baseY = entry->y;
    return 0;
}
