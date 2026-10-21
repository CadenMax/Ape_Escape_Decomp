#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
s32 Mechanism_SpinStartUpdate_80143534(Mechanism *e) {
    RoomObj *obj;
    s32 angle;
    s32 spin;

    obj = &D_800EC410_game.roomObjs[e->roomObj];

    switch (e->state) {
    case 0:
        break;
    case 1:
        e->state = 2;
        e->unk6 = 0;
        obj->unk1C = 2;
        obj->unk36 = 0;
        obj->kind |= 0x103;
        obj->flags = (obj->flags & 0xFFF0) | 2;
        angle = obj->phase * 2;
        obj->phase = angle / 360;
        break;
    case 2:
        e->unk6++;
        if (e->unkA < e->unk6) {
            e->state = 3;
            e->unk6 = e->unkA;
        }

        obj->unk2C = 360 - (e->unk6 * (360 - __builtin_abs(e->unk8))) / e->unkA;

        if (e->unk8 < 0) {
            spin = obj->unk2C;
            obj->unk2C = -spin;
        }
        break;
    }

    return 0;
}
