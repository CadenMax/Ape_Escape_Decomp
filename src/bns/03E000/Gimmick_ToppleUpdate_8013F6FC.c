#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern void RoomModel_RotateByDir_80091CE4(s32, s32, s32);

s32 Gimmick_ToppleUpdate_8013F6FC(SpawnEntry *g) {
    RoomObj *e;
    u16 oldSize;

    e = &D_800EC410_game.roomObjs[g->roomObj];
    switch (g->state) {
    case 0:
        if ((e->unk34 != 0) || (e->unk36 != 0)) {
            g->state = 1;
            g->unk6 = 0;
            e->flags |= 0x8000;
            e->z -= (s16)e->sizeZ / 2;
            g->unk8 = 7;
        }
        break;
    case 1:
        g->unk6 += 0x80;
        if ((s16)g->unk6 >= 0x400) {
            g->unk6 = 0x400;
            g->state = 2;
            switch (g->unk8) {
            case 6:
                oldSize = e->sizeZ;
                e->sizeZ = (s16)e->sizeY / 2;
                e->z += (s16)e->sizeY / 2;
                e->y += oldSize;
                e->sizeY = (s16)oldSize * 2;
                break;
            case 2:
                oldSize = e->sizeX;
                e->sizeX = (s16)e->sizeY / 2;
                e->x -= (s16)e->sizeY / 2;
                e->y += oldSize;
                e->sizeY = (s16)oldSize * 2;
                break;
            case 7:
                oldSize = e->sizeZ;
                e->sizeZ = (s16)e->sizeY / 2;
                e->z -= (s16)e->sizeY / 2;
                e->y += oldSize;
                e->sizeY = (s16)oldSize * 2;
                break;
            case 3:
                oldSize = e->sizeX;
                e->sizeX = (s16)e->sizeY / 2;
                e->x += (s16)e->sizeY / 2;
                e->y += oldSize;
                e->sizeY = (s16)oldSize * 2;
                break;
            }
            e->unk1C = 0x20;
        }
    case 2:
        RoomModel_RotateByDir_80091CE4(g->unk8, e->model, (s16)g->unk6);
        break;
    }
    return 0;
}
