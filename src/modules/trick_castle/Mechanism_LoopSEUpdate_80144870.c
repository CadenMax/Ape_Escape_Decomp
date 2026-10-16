#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

extern s32 Sound_SetSEPosVolume_80087C0C(s32, s32, s32, RoomObj *);

s32 Mechanism_LoopSEUpdate_80144870(Mechanism *e) {
    Sound_SetSEPosVolume_80087C0C(0xB1, e->unk8, 0x1000, &D_800EC410_game.roomObjs[e->roomObj]);
    return 0;
}
