#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg0 {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
} Arg0;

extern Game D_800EC410;
extern RoomModel *D_800B4E24;

s32 func_80091768(Arg0 *arg0) {
    RoomObj *entry;
    s32 idx;

    entry = &D_800EC410.roomObjs[arg0->unk4];
    entry->flags = (entry->flags & 0xFFF0) | 1;
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    if (arg0->unk8 == 0) {
        idx = entry->model;
        if (idx >= 0) {
            D_800B4E24[idx].areaMask = 0;
        }
    }
    return 0;
}
