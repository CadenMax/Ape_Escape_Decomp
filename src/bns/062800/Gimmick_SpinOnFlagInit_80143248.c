#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern s16 D_800AFB00_slideZFlag;

s32 Gimmick_SpinOnFlagInit_80143248(SpawnEntry *arg0) {
    RoomObj *e;
    s32 t;
    u16 v;

    e = &D_800EC410_game.roomObjs[arg0->roomObj];
    if (D_800AFB00_slideZFlag != 0) {
        t = e->phase * 2;
        v = arg0->unk8;
        e->unk1C = 2;
        e->unk36 = 0;
        e->unk2C = v;
        e->kind |= 0x103;
        e->flags = (e->flags & 0xFFF0) | 2;
        e->phase = t / 360;
    }
    return 0;
}
