#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

extern void SwingDoor_RotateBox_8008EDDC(RoomObj *, s16, s32);
extern void SwingDoor_SetModelAngle_8008F3E8(SpawnEntry *, s16);

s32 SwingDoor_Init_8008E6A0(SpawnEntry *arg0) {
    RoomObj *e;

    e = &D_800EC410_game.roomObjs[arg0->roomObj];
    e->sizeX /= 2;
    e->sizeZ /= 2;
    switch (arg0->unk8) {
    case 0:
        e->x -= e->sizeX;
        e->z += e->sizeZ;
        e->baseX = e->x - e->sizeX;
        e->baseZ = e->z;
        arg0->unkE = e->sizeX * 4;
        arg0->unk10 = e->sizeZ + 0x600;
        break;
    case 7:
        e->x -= e->sizeX;
        e->z += e->sizeZ;
        e->baseX = e->x;
        e->baseZ = e->z + e->sizeZ;
        arg0->unkE = e->sizeX + 0x600;
        arg0->unk10 = e->sizeZ * 4;
        break;
    case 1:
        e->x += e->sizeX;
        e->z += e->sizeZ;
        e->baseX = e->x + e->sizeX;
        e->baseZ = e->z;
        arg0->unkE = e->sizeX * 4;
        arg0->unk10 = e->sizeZ + 0x600;
        break;
    case 2:
        e->x += e->sizeX;
        e->z += e->sizeZ;
        e->baseX = e->x;
        e->baseZ = e->z + e->sizeZ;
        arg0->unkE = e->sizeX + 0x600;
        arg0->unk10 = e->sizeZ * 4;
        break;
    case 4:
        e->x += e->sizeX;
        e->z -= e->sizeZ;
        e->baseX = e->x + e->sizeX;
        e->baseZ = e->z;
        arg0->unkE = e->sizeX * 4;
        arg0->unk10 = e->sizeZ + 0x600;
        break;
    case 3:
        e->x += e->sizeX;
        e->z -= e->sizeZ;
        e->baseX = e->x;
        e->baseZ = e->z - e->sizeZ;
        arg0->unkE = e->sizeX + 0x600;
        arg0->unk10 = e->sizeZ * 4;
        break;
    case 5:
        e->x -= e->sizeX;
        e->z -= e->sizeZ;
        e->baseX = e->x - e->sizeX;
        e->baseZ = e->z;
        arg0->unkE = e->sizeX * 4;
        arg0->unk10 = e->sizeZ + 0x600;
        break;
    case 6:
        e->x -= e->sizeX;
        e->z -= e->sizeZ;
        e->baseX = e->x;
        e->baseZ = e->z - e->sizeZ;
        arg0->unkE = e->sizeX + 0x600;
        arg0->unk10 = e->sizeZ * 4;
        break;
    }
    e->baseY = e->y;
    if (arg0->type == 1) {
        if (arg0->unkC != 0) {
            e->flags |= 0x8000;
            arg0->state = 0;
            arg0->unk6 = 0x400;
            SwingDoor_SetModelAngle_8008F3E8(arg0, e->model);
        } else {
            arg0->state = 3;
            arg0->unk6 = 0;
        }
    } else if (arg0->unkC == 0) {
        arg0->state = 4;
        arg0->unk6 = 0;
    } else {
        SwingDoor_RotateBox_8008EDDC(e, arg0->unk8, 2);
        arg0->state = 1;
        arg0->unk6 = 0x400;
        SwingDoor_SetModelAngle_8008F3E8(arg0, e->model);
    }
    return 0;
}
