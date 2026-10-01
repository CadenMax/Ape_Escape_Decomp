#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Node {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8[4];
    s16 unk10;
    s16 unk12;
    s16 unk14;
} Node;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Gimmick_HitBreakInit_8013FC2C(Node *self) {
    RoomObj *obj;
    RoomObj *link;
    SpawnEntry *e;
    s16 tmp;
    s32 i;

    obj = &D_800EC410_game.roomObjs[self->unk4];
    if (self->unk8[0] == 0) {
        self->unk2 = 0;
        self->unk6 = 0;
    } else {
        self->unk2 = 2;
        tmp = obj->model;
        if (tmp >= 0) {
            D_800B4E24_roomModels[tmp].areaMask = 0;
        }
        obj->flags |= 0x8000;
        for (i = 1; i < 4; i++) {
            tmp = self->unk8[i];
            if (tmp >= 0) {
                link = &D_800EC410_game.roomObjs[tmp];
                link->flags = (link->flags & 0xFFF0) | 1;
            }
        }
        tmp = self->unk14;
        if (tmp >= 0) {
            e = &D_800EC410_game.spawnEntries[tmp];
            e->unkA = 0;
        }
    }
    return 0;
}
