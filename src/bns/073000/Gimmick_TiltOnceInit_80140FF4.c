#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg0 {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ u8 pad8[0xE];
    /* 0x16 */ s16 unk16;
} Arg0;

extern Game D_800EC410_game;
extern s32 TiltPanel_UpdateBox_80092404(Arg0 *, RoomObj *, s32, s32);

s32 Gimmick_TiltOnceInit_80140FF4(Arg0 *g) {
    RoomObj *obj;
    s32 sizeX;
    s32 sizeY;

    obj = D_800EC410_game.roomObjs + g->unk4;
    obj->baseX = obj->x;
    obj->baseY = obj->y;
    obj->baseZ = obj->z;
    sizeX = ((u16)obj->sizeX);
    sizeY = ((u16)obj->sizeY);
    obj->unk32 = sizeX;
    obj->unk34 = sizeY;
    obj->unk36 = obj->sizeZ;
    g->unk2 = 0;
    g->unk6 = 0;
    g->unk16 = 0;
    obj->shape = TiltPanel_UpdateBox_80092404(g, obj, sizeX, sizeY);
    return 0;
}
