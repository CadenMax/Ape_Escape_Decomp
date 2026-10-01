#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Box {
    s16 x0;
    s16 y0;
    s16 z0;
    s16 x1;
    s16 y1;
    s16 z1;
} Box;

extern Game D_800EC410_game;

void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
void Gimmick_HazardBox_80091E04(s32, Box *, s32);

s32 Gimmick_HazardUpdate_80140738(SpawnEntry *e) {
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
    box.x0 = obj->x;
    box.y0 = obj->y + 0x20;
    box.z0 = obj->z;
    box.x1 = obj->sizeX + 0x60;
    box.y1 = obj->sizeY + 0x40;
    box.z1 = obj->sizeZ + 0x60;
    Gimmick_HazardBox_80091E04(e->unk8, &box, 0x80);
    return 0;
}
