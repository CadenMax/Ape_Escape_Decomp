#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    s8  pad00[4];
    s16 unk4;
    s8  pad06[2];
    s16 unk8;
} Arg;

typedef struct Box {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s16 x2;
    s16 y2;
} Box;

extern Game D_800EC410_game;
extern void Gimmick_HazardBox_80091E04(s32, Box *, s32);

s32 Gimmick_ObjHazardUpdate_80140BD0(Arg *e) {
    Box box;
    RoomObj *obj;
    s16 t;

    obj = D_800EC410_game.roomObjs + e->unk4;
    obj->flags |= 0x8000;
    t = e->unk8;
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
    box.x0 = obj->x;
    box.y0 = obj->y + 0x20;
    box.x1 = obj->z;
    box.y1 = obj->sizeX + 0x60;
    box.x2 = obj->sizeY + 0x40;
    box.y2 = obj->sizeZ + 0x60;
    Gimmick_HazardBox_80091E04(e->unk8, &box, 0x80);
    return 0;
}
