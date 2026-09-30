#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    s16 unk00;
    s16 unk02;
    s16 unk04;
    u16 unk06;
    s16 unk08;
} Arg;

extern Game D_800EC410;
extern void func_80091CE4(s32, s32, s32);

s32 func_8013F6FC(Arg *arg0) {
    RoomObj *e;
    u16 temp;

    e = &D_800EC410.roomObjs[arg0->unk04];
    switch (arg0->unk02) {
    case 0:
        if ((e->unk34 != 0) || (e->unk36 != 0)) {
            arg0->unk02 = 1;
            arg0->unk06 = 0;
            e->flags |= 0x8000;
            e->z -= (s16)e->sizeZ / 2;
            arg0->unk08 = 7;
        }
        break;
    case 1:
        arg0->unk06 += 0x80;
        if ((s16)arg0->unk06 >= 0x400) {
            arg0->unk06 = 0x400;
            arg0->unk02 = 2;
            switch (arg0->unk08) {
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
        func_80091CE4(arg0->unk08, e->model, (s16)arg0->unk06);
        break;
    }
    return 0;
}
