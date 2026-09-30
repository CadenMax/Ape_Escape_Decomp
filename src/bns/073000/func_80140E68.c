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
s32 func_80140E68(Arg *arg0) {
    RoomObj *temp;
    s16 idx;

    temp = D_800EC410_game.roomObjs + arg0->unk4;
    temp->flags = (temp->flags & 0xFFF0) | 1;
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    idx = temp->model;
    if (idx >= 0) {
        D_800B4E24_roomModels[idx].areaMask = 0;
    }
    return 0;
}
