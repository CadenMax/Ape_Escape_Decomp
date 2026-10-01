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

extern void func_8002FCE0(SVECTOR *g, s32 arg1);
extern void Sound_PlaySE_800878D0(s32);

s32 Gimmick_TipUpUpdate_801409F8(Entity *g) {
    SVECTOR rot;
    RoomObj *obj;
    SpawnEntry *spawn;

    obj = &D_800EC410_game.roomObjs[g->unk04];
    switch (g->unk02) {
    case 4:
        spawn = D_800EC410_game.spawnEntries + g->unk12;
        if (spawn->unk6 != 0) {
            g->unk02 = 5;
        }
        break;
    case 5:
        g->unk06 += g->unk08;
        if ((s16)g->unk06 == g->unk08 * 3) {
            Sound_PlaySE_800878D0(0xB7);
        }
        if ((s16)g->unk06 > 0x400) {
            g->unk06 = 0x400;
            g->unk02 = 1;
            obj->x = obj->baseX - obj->sizeX + 0x40;
            obj->sizeY = obj->sizeY + obj->sizeX * 2;
            obj->sizeX = 0x40;
            obj->flags &= 0x7FFF;
        }
        rot.vx = rot.vy = 0;
        rot.vz = -g->unk06;
        if (g->unk0C >= 0) {
            func_8002FCE0(&rot, D_800B4E24_roomModels[g->unk0C].mtx);
        }
        break;
    case 3:
        break;
    }
    return 0;
}
