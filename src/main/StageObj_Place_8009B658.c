#include "ctx.h"
#include "game.h"
#include "roomobj.h"
#include "stageobj.h"
#include "gadget.h"

typedef struct Struct80090FEC {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Struct80090FEC;

extern Game D_800EC410_game;
extern StageObj *D_800B4E84_stageObj;
extern Gadgets D_800F51E0_gadgets;

extern s16 func_8002FB70(s32);
extern s16 func_8002FC40(s32);

void StageObj_Place_8009B658(s32 arg0, s32 arg1, s32 arg2, Struct80090FEC *arg3) {
    StageObj *ptr;
    RoomObj *item;
    s16 temp;

    ptr = D_800B4E84_stageObj;
    ptr->roomObj = &D_800EC410_game.roomObjs[arg1];
    ptr->roomObjIdx = arg1;
    temp = func_8002FB70(arg2);
    ptr->dir.vx = temp;
    ptr->savedDir.vx = temp;
    temp = func_8002FC40(arg2);
    item = ptr->roomObj;
    ptr->dir.vz = temp;
    ptr->savedDir.vz = temp;
    ptr->dir.vy = 0;
    ptr->savedDir.vy = 0;
    ptr->kind = arg0;
    temp = item->x;
    ptr->posX = temp;
    ptr->savedX = temp;
    temp = item->y;
    ptr->posY = temp;
    ptr->savedY = temp;
    temp = item->z;
    ptr->posZ = temp;
    ptr->savedZ = temp;

    switch (arg0) {
    case 1:
        D_800F51E0_gadgets.stageObjFlags |= 4;
        ptr->roomObj->sizeX = 0x80;
        ptr->roomObj->sizeY = 0xC0;
        ptr->roomObj->sizeZ = 0x80;
        break;
    case 2:
        D_800F51E0_gadgets.stageObjFlags |= 8;
        ptr->roomObj->sizeX = 0x80;
        ptr->roomObj->sizeY = 0x80;
        ptr->roomObj->sizeZ = 0x80;
        break;
    }
}
