#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
} Arg;

extern Game D_800EC410;

extern void func_8008EDDC(RoomObj *, s16, s32);
extern void func_8008F3E8(Arg *, s16);

s32 func_8008E6A0(Arg *arg0) {
    RoomObj *e;

    e = &D_800EC410.roomObjs[arg0->unk4];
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
    if (arg0->unk0 == 1) {
        if (arg0->unkC != 0) {
            e->flags |= 0x8000;
            arg0->unk2 = 0;
            arg0->unk6 = 0x400;
            func_8008F3E8(arg0, e->model);
        } else {
            arg0->unk2 = 3;
            arg0->unk6 = 0;
        }
    } else if (arg0->unkC == 0) {
        arg0->unk2 = 4;
        arg0->unk6 = 0;
    } else {
        func_8008EDDC(e, arg0->unk8, 2);
        arg0->unk2 = 1;
        arg0->unk6 = 0x400;
        func_8008F3E8(arg0, e->model);
    }
    return 0;
}
