#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern s16 D_800AFB00_slideZFlag;

s32 Mechanism_SpinOnFlagInit_80143248(Mechanism *e) {
    RoomObj *obj;
    s32 angle;
    u16 speed;

    obj = &D_800EC410_game.roomObjs[e->roomObj];

    if (D_800AFB00_slideZFlag != 0) {
        angle = obj->phase * 2;
        speed = e->unk8;
        obj->unk1C = 2;
        obj->unk36 = 0;
        obj->unk2C = speed;
        obj->kind |= 0x103;
        obj->flags = (obj->flags & 0xFFF0) | 2;
        obj->phase = angle / 360;
    }

    return 0;
}
