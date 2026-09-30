#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Entity {
    s16 unk00;
    s16 unk02;
    s16 unk04;
    u16 unk06;
    s16 unk08;
    s16 unk0A;
    s16 unk0C;
    s16 unk0E;
    s16 unk10;
    s16 unk12;
} Entity;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void func_8002FCE0(SVECTOR *arg0, s32 arg1);

s32 Gimmick_TipUpInit_801408E0(Entity *arg0) {
    SVECTOR sp10;
    RoomObj *e;
    SpawnEntry *b;

    e = &D_800EC410_game.roomObjs[arg0->unk04];
    e->baseX = e->x;
    e->baseY = e->y;
    e->baseZ = e->z;
    b = D_800EC410_game.spawnEntries + arg0->unk12;
    if (b->unk6 != 0) {
        arg0->unk06 = 0x400;
        arg0->unk02 = 1;
        e->x = e->baseX - e->sizeX + 0x40;
        e->sizeY = e->sizeY + e->sizeX * 2;
        e->sizeX = 0x40;
        sp10.vx = sp10.vy = 0;
        sp10.vz = -arg0->unk06;
        if (arg0->unk0C >= 0) {
            func_8002FCE0(&sp10, D_800B4E24_roomModels[arg0->unk0C].mtx);
        }
    } else {
        arg0->unk02 = 4;
        arg0->unk06 = 0;
    }
    return 0;
}
