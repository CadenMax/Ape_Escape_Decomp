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

s32 Gimmick_ObjHazardUpdate_80140BD0(Arg *arg0) {
    Box sp10;
    RoomObj *e;
    s16 t;

    e = D_800EC410_game.roomObjs + arg0->unk4;
    e->flags |= 0x8000;
    t = arg0->unk8;
    if (t >= 0) {
        if (t < 2) {
            if (e->sizeX < 0x40) {
                return 0;
            }
        } else if (t < 4) {
            if (e->sizeZ < 0x40) {
                return 0;
            }
        }
    }
    sp10.x0 = e->x;
    sp10.y0 = e->y + 0x20;
    sp10.x1 = e->z;
    sp10.y1 = e->sizeX + 0x60;
    sp10.x2 = e->sizeY + 0x40;
    sp10.y2 = e->sizeZ + 0x60;
    Gimmick_HazardBox_80091E04(arg0->unk8, &sp10, 0x80);
    return 0;
}
