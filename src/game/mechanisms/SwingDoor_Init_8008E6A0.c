#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

extern void SwingDoor_RotateBox_8008EDDC(RoomObj *, s16, s32);
extern void SwingDoor_SetModelAngle_8008F3E8(Mechanism *, s16);

s32 SwingDoor_Init_8008E6A0(Mechanism *e) {
    RoomObj *obj;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->sizeX /= 2;
    obj->sizeZ /= 2;

    switch (e->unk8) {
    case 0:
        obj->x -= obj->sizeX;
        obj->z += obj->sizeZ;
        obj->baseX = obj->x - obj->sizeX;
        obj->baseZ = obj->z;
        e->unkE = obj->sizeX * 4;
        e->unk10 = obj->sizeZ + 0x600;
        break;
    case 7:
        obj->x -= obj->sizeX;
        obj->z += obj->sizeZ;
        obj->baseX = obj->x;
        obj->baseZ = obj->z + obj->sizeZ;
        e->unkE = obj->sizeX + 0x600;
        e->unk10 = obj->sizeZ * 4;
        break;
    case 1:
        obj->x += obj->sizeX;
        obj->z += obj->sizeZ;
        obj->baseX = obj->x + obj->sizeX;
        obj->baseZ = obj->z;
        e->unkE = obj->sizeX * 4;
        e->unk10 = obj->sizeZ + 0x600;
        break;
    case 2:
        obj->x += obj->sizeX;
        obj->z += obj->sizeZ;
        obj->baseX = obj->x;
        obj->baseZ = obj->z + obj->sizeZ;
        e->unkE = obj->sizeX + 0x600;
        e->unk10 = obj->sizeZ * 4;
        break;
    case 4:
        obj->x += obj->sizeX;
        obj->z -= obj->sizeZ;
        obj->baseX = obj->x + obj->sizeX;
        obj->baseZ = obj->z;
        e->unkE = obj->sizeX * 4;
        e->unk10 = obj->sizeZ + 0x600;
        break;
    case 3:
        obj->x += obj->sizeX;
        obj->z -= obj->sizeZ;
        obj->baseX = obj->x;
        obj->baseZ = obj->z - obj->sizeZ;
        e->unkE = obj->sizeX + 0x600;
        e->unk10 = obj->sizeZ * 4;
        break;
    case 5:
        obj->x -= obj->sizeX;
        obj->z -= obj->sizeZ;
        obj->baseX = obj->x - obj->sizeX;
        obj->baseZ = obj->z;
        e->unkE = obj->sizeX * 4;
        e->unk10 = obj->sizeZ + 0x600;
        break;
    case 6:
        obj->x -= obj->sizeX;
        obj->z -= obj->sizeZ;
        obj->baseX = obj->x;
        obj->baseZ = obj->z - obj->sizeZ;
        e->unkE = obj->sizeX + 0x600;
        e->unk10 = obj->sizeZ * 4;
        break;
    }

    obj->baseY = obj->y;
    // unk6 is the swing angle (0 .. 0x400); unkE/unk10 are the x/z half-extents of the area Mechanism_ActorInBox_8008EC38 tests (type 1); unkC != 0 starts it swung (unk6 = 0x400)
    if (e->type == 1) {
        if (e->unkC != 0) {
            obj->flags |= 0x8000;
            e->state = 0;
            e->unk6 = 0x400;
            SwingDoor_SetModelAngle_8008F3E8(e, obj->model);
        } else {
            e->state = 3;
            e->unk6 = 0;
        }
    } else if (e->unkC == 0) {
        e->state = 4;
        e->unk6 = 0;
    } else {
        SwingDoor_RotateBox_8008EDDC(obj, e->unk8, 2);
        e->state = 1;
        e->unk6 = 0x400;
        SwingDoor_SetModelAngle_8008F3E8(e, obj->model);
    }

    return 0;
}
