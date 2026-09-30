#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void CrypticRelics_PathLerp_8013E54C(RoomObj *);

s32 Gimmick_PathMoverInit_8013E3A4(SpawnEntry *arg0) {
    RoomObj *obj;
    s16 idx;

    obj = &D_800EC410_game.roomObjs[arg0->roomObj];
    obj->flags = (obj->flags & 0xFFF0) | 1;
    arg0->unk6 = 0;
    arg0->state = arg0->unk14;
    if (arg0->unk8 == 0) {
        idx = obj->model;
        if (idx >= 0) {
            D_800B4E24_roomModels[idx].areaMask = 0;
        }
    }
    if (arg0->unk14 == 1) {
        idx = obj->model;
        if (idx >= 0) {
            D_800B4E24_roomModels[idx].areaMask = 0xFFFF;
        }
        arg0->state = 2;
        while (obj->unk32 < arg0->unkC * 2 + 1) {
            CrypticRelics_PathLerp_8013E54C(obj);
        }
    }
    return 0;
}
