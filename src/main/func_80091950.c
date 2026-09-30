#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Struct80091950 {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
} Struct80091950;

extern Game D_800EC410;

extern void func_80091BD0(RoomObj *, Struct80091950 *);

s32 func_80091950(Struct80091950 *arg0) {
    RoomObj *temp;

    temp = &D_800EC410.roomObjs[arg0->unk4];
    temp->flags = (temp->flags & 0xFFF0) | 1;
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    temp->unk32 = temp->sizeX;
    temp->unk34 = temp->sizeY;
    temp->unk36 = temp->sizeZ;
    if (temp->model >= 0) {
        func_80091BD0(temp, arg0);
    }
    return 0;
}
