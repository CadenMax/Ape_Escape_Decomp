#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Arg0;

extern Game D_800EC410;
extern RoomModel *D_800B4E24;

s32 func_800917E4(Arg0 *arg0) {
    RoomObj *entry;
    s32 idx;

    entry = &D_800EC410.roomObjs[arg0->unk4];
    idx = entry->model;
    entry->flags = (entry->flags & 0xFFF0) | 1;
    if (idx >= 0) {
        D_800B4E24[idx].areaMask = 0;
    }
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    return 0;
}
