#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Box {
    s16 x;                              // box centre x = room object x
    s16 y;                              // box base y = room object y + 0x20 (y grows down: the box spans y - sizeY .. y)
    s16 z;                              // box centre z = room object z
    s16 sizeX;                          // half-width = room object sizeX + 0x60
    s16 sizeY;                          // height above y = room object sizeY + 0x40
    s16 sizeZ;                          // half-depth = room object sizeZ + 0x60
} Box;

extern Game D_800EC410_game;

void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
void Mechanism_HazardBox_80091E04(s32, Box *, s32);

s32 Mechanism_HazardUpdate_80140738(Mechanism *e) {
    Box box;
    RoomObj *obj;
    s16 kind;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->flags |= 0x8000;

    if (obj->unk22 == 0x64) {
        Sound_PlaySEAt_80087AF8(0xB7, obj);
    }

    kind = e->unk8;
    if (kind >= 0) {
        if (kind < 2) {
            if (obj->sizeX < 0x40) {
                return 0;
            }
        } else if (kind < 4) {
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
    Mechanism_HazardBox_80091E04(e->unk8, &box, 0x80);
    return 0;
}
