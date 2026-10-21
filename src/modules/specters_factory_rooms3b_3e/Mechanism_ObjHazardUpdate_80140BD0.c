#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    s8  pad00[4];
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s8  pad06[2];
    s16 mode;                           // push direction mode for Mechanism_HazardBox_80091E04; modes 0-1 skip when the room object's sizeX < 0x40, modes 2-3 when its sizeZ < 0x40
} Arg;

typedef struct Box {
    s16 x;                              // box centre x = room object x (:43)
    s16 y;                              // box base y = room object y + 0x20 (:44); the box spans y - sizeY .. y (y grows down)
    s16 z;                              // box centre z = room object z (:45)
    s16 sizeX;                          // half-width = room object sizeX + 0x60 (:46)
    s16 sizeY;                          // height above y = room object sizeY + 0x40 (:47)
    s16 sizeZ;                          // half-depth = room object sizeZ + 0x60 (:48)
} Box;

extern Game D_800EC410_game;
extern void Mechanism_HazardBox_80091E04(s32, Box *, s32);

s32 Mechanism_ObjHazardUpdate_80140BD0(Arg *e) {
    Box box;
    RoomObj *obj;
    s16 t;

    obj = D_800EC410_game.roomObjs + e->roomObj;
    obj->flags |= 0x8000;
    t = e->mode;
    if (t >= 0) {
        if (t < 2) {
            if (obj->sizeX < 0x40) {
                return 0;
            }
        } else if (t < 4) {
            if (obj->sizeZ < 0x40) {
                return 0;
            }
        }
    }

    box.x = obj->x;
    box.y = obj->y + 0x20;
    box.z = obj->z;
    box.sizeX = obj->sizeX + 0x60;
    box.sizeY = obj->sizeY + 0x40;
    box.sizeZ = obj->sizeZ + 0x60;
    Mechanism_HazardBox_80091E04(e->mode, &box, 0x80);
    return 0;
}
