#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Cmd {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 unk06;
    /* 0x08 */ s16 unk08;
    /* 0x0A */ u16 unk0A;
    /* 0x0C */ s16 unk0C;
    /* 0x0E */ u16 unk0E;
} Cmd;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Gimmick_SlideXInit_8013F330(Cmd *arg0) {
    RoomObj *ent;
    SpawnEntry *anim;
    s32 idx;
    u16 val;

    ent = &D_800EC410_game.roomObjs[arg0->unk04];
    ent->flags = (ent->flags & 0xFFF0) | 1;
    anim = &D_800EC410_game.spawnEntries[arg0->unk08];
    if (anim->state == 0) {
        arg0->unk02 = 0;
        arg0->unk06 = 0;
        ent->baseX = ent->x;
    } else {
        arg0->unk06 = 0;
        arg0->unk02 = 2;
        val = ent->x + (arg0->unk0A * arg0->unk0E);
        idx = ent->model;
        ent->x = val;
        if (idx >= 0) {
            D_800B4E24_roomModels[idx].posX = val;
        }
    }
    return 0;
}
