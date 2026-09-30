#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u16 unk6;
    s16 unk8;
} Arg0;

extern RoomModel *D_800B4E24_roomModels;
extern Game D_800EC410_game;

s32 Gimmick_DelayedMoverUpdate_80141090(Arg0 *arg0) {
    RoomObj *ent;
    s16 idx;
    u16 cnt;

    ent = D_800EC410_game.roomObjs + arg0->unk4;
    if (arg0->unk2 == 0) {
        cnt = arg0->unk6 + 1;
        arg0->unk6 = cnt;
        if (arg0->unk8 < (s16)cnt) {
            arg0->unk2 = 1;
            idx = ent->model;
            if (idx >= 0) {
                D_800B4E24_roomModels[idx].areaMask = 0xFFFFU;
            }
            ent->flags = (ent->flags & 0xFFF0) | 2;
        }
    }
    return 0;
}
