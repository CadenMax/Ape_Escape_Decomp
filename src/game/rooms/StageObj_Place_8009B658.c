#include "ctx.h"
#include "game.h"
#include "roomobj.h"
#include "stageobj.h"
#include "gadget.h"

typedef struct Struct80090FEC {
    s16 type;                           // SpawnEntry.type (include/roomobj.h:91)
    s16 state;                          // SpawnEntry.state (include/roomobj.h:92)
    s16 roomObj;                        // SpawnEntry.roomObj (include/roomobj.h:93)
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Struct80090FEC;

extern Game D_800EC410_game;
extern StageObj *D_800B4E84_stageObj;
extern Gadgets D_800F51E0_gadgets;

extern s16 rsin(s32);
extern s16 rcos(s32);

// entry (the caller's spawn entry) is unused
void StageObj_Place_8009B658(s32 kind, s32 objIdx, s32 angle, Struct80090FEC *entry) {
    StageObj *so;
    RoomObj *obj;
    s16 temp;

    so = D_800B4E84_stageObj;
    so->roomObj = &D_800EC410_game.roomObjs[objIdx];
    so->roomObjIdx = objIdx;
    temp = rsin(angle);
    so->dir.vx = temp;
    so->savedDir.vx = temp;
    temp = rcos(angle);
    obj = so->roomObj;
    so->dir.vz = temp;
    so->savedDir.vz = temp;
    so->dir.vy = 0;
    so->savedDir.vy = 0;
    so->kind = kind;
    temp = obj->x;
    so->posX = temp;
    so->savedX = temp;
    temp = obj->y;
    so->posY = temp;
    so->savedY = temp;
    temp = obj->z;
    so->posZ = temp;
    so->savedZ = temp;

    switch (kind) {
    case 1:
        D_800F51E0_gadgets.stageObjFlags |= 4;
        so->roomObj->sizeX = 0x80;
        so->roomObj->sizeY = 0xC0;
        so->roomObj->sizeZ = 0x80;
        break;
    case 2:
        D_800F51E0_gadgets.stageObjFlags |= 8;
        so->roomObj->sizeX = 0x80;
        so->roomObj->sizeY = 0x80;
        so->roomObj->sizeZ = 0x80;
        break;
    }
}
