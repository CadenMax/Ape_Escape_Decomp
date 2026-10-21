#include "ctx.h"
#include "game.h"

typedef struct Frame {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;                           // with unk8/unkA: copied into RoomObj.sizeX/Y/Z here; RoomObjKind08_PathStep_80089E4C.c copies them to sizeX/Y/Z for kind 12 (:160-162) but reads them as rotations in degrees*100 for kind 8 (:119-121) and as scale numerators for the other kinds (:139-141), so the role depends on the kind
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 next;                           // index of the next path node
} Frame;

typedef struct Entity {
    u8 unk00[0x6];
    s16 sizeX;                          // 0x06 RoomObj.sizeX
    s16 sizeY;                          // 0x08 RoomObj.sizeY
    s16 sizeZ;                          // 0x0A RoomObj.sizeZ
    u8 unk0C[0x16];
    s16 unk22;
    u8 unk24[0xE];
    s16 unk32;
} Entity;

extern Game D_800EC410_game;

s32 Mechanism_PathSkipNode_8013ED24(Entity *obj) {
    Frame *frame;
    s16 next;

    if (obj->unk22 < 0) {
        return 0;
    }

    frame = &((Frame *)D_800EC410_game.pathNodes)[obj->unk22];
    obj->sizeX = frame->unk6;
    obj->sizeY = frame->unk8;
    obj->sizeZ = frame->unkA;
    next = ((Frame *)D_800EC410_game.pathNodes)[obj->unk22].next;
    obj->unk32 = obj->unk32 + 1;
    obj->unk22 = next;
    return 0;
}
