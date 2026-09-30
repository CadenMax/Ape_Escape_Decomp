#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern void RoomModel_RotateByDir_80091CE4(s32, s32, s32);

s32 Gimmick_ToppleUpdate_8013F6FC(SpawnEntry *arg0) {
    RoomObj *e;
    u16 temp;

    e = &D_800EC410_game.roomObjs[arg0->roomObj];
    switch (arg0->state) {
    case 0:
        if ((e->unk34 != 0) || (e->unk36 != 0)) {
            arg0->state = 1;
            arg0->unk6 = 0;
            e->flags |= 0x8000;
            e->z -= (s16)e->sizeZ / 2;
            arg0->unk8 = 7;
        }
        break;
    case 1:
        arg0->unk6 += 0x80;
        if ((s16)arg0->unk6 >= 0x400) {
            arg0->unk6 = 0x400;
            arg0->state = 2;
            switch (arg0->unk8) {
            case 6:
                temp = e->sizeZ;
                e->sizeZ = (s16)e->sizeY / 2;
                e->z += (s16)e->sizeY / 2;
                e->y += temp;
                e->sizeY = (s16)temp * 2;
                break;
            case 2:
                temp = e->sizeX;
                e->sizeX = (s16)e->sizeY / 2;
                e->x -= (s16)e->sizeY / 2;
                e->y += temp;
                e->sizeY = (s16)temp * 2;
                break;
            case 7:
                temp = e->sizeZ;
                e->sizeZ = (s16)e->sizeY / 2;
                e->z -= (s16)e->sizeY / 2;
                e->y += temp;
                e->sizeY = (s16)temp * 2;
                break;
            case 3:
                temp = e->sizeX;
                e->sizeX = (s16)e->sizeY / 2;
                e->x += (s16)e->sizeY / 2;
                e->y += temp;
                e->sizeY = (s16)temp * 2;
                break;
            }
            e->unk1C = 0x20;
        }
    case 2:
        RoomModel_RotateByDir_80091CE4(arg0->unk8, e->model, (s16)arg0->unk6);
        break;
    }
    return 0;
}
