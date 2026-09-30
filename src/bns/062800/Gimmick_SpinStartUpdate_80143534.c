#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
s32 Gimmick_SpinStartUpdate_80143534(SpawnEntry *arg0) {
    RoomObj *ent;
    s32 t;
    s32 u;

    ent = &D_800EC410_game.roomObjs[arg0->roomObj];
    switch (arg0->state) {
    case 0:
        break;
    case 1:
        arg0->state = 2;
        arg0->unk6 = 0;
        ent->unk1C = 2;
        ent->unk36 = 0;
        ent->kind |= 0x103;
        ent->flags = (ent->flags & 0xFFF0) | 2;
        t = ent->phase * 2;
        ent->phase = t / 360;
        break;
    case 2:
        arg0->unk6++;
        if (arg0->unkA < arg0->unk6) {
            arg0->state = 3;
            arg0->unk6 = arg0->unkA;
        }
        ent->unk2C = 360 - (arg0->unk6 * (360 - __builtin_abs(arg0->unk8))) / arg0->unkA;
        if (arg0->unk8 < 0) {
            u = ent->unk2C;
            ent->unk2C = -u;
        }
        break;
    }
    return 0;
}
