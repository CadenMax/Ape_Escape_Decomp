#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Arg;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

// Gimmick init for D_800AF948_gimmickTables[0x37]/[0x67] entry 1. It sets the box mode (flags low nibble) to 1, hides the model (areaMask 0), and sets state 0 and unk6 0.
s32 Gimmick_DelayedAppearInit_80140E68(Arg *e) {
    RoomObj *obj;
    s16 model;

    obj = D_800EC410_game.roomObjs + e->unk4;
    obj->flags = (obj->flags & 0xFFF0) | 1;
    e->unk2 = 0;
    e->unk6 = 0;
    model = obj->model;
    if (model >= 0) {
        D_800B4E24_roomModels[model].areaMask = 0;
    }
    return 0;
}
