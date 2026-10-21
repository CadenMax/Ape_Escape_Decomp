#include "ctx.h"
#include "roommodel.h"
#include "game.h"

typedef struct EntA {
    s16 x;                              // 0x00 RoomObj.x
    s16 y;                              // 0x02 RoomObj.y
    s16 z;                              // 0x04 RoomObj.z
    s8 pad6[6];
    s16 phase;                          // 0x0C RoomObj.phase: frame within the path segment
    s16 model;                          // 0x0E RoomObj.model
    s8 pad10[0x10];
    s16 areaMask;                       // 0x20 RoomObj.areaMask
    s16 unk22;
    s16 baseX;                          // 0x24 RoomObj.baseX: segment start
    s16 baseY;                          // 0x26 RoomObj.baseY
    s16 baseZ;                          // 0x28 RoomObj.baseZ
    s8 pad2A[8];
    s16 unk32;
    s8 pad34[4];
} EntA;

typedef struct Node {
    s16 x;                              // node position x
    s16 y;                              // node position y
    s16 z;                              // node position z
    s8 pad6[6];
    s16 duration;                       // segment length: the move takes duration * 2 frames; <= 0 = pass through this node at once
    u16 next;                           // index of the next path node
} Node;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern s32 RoomObj_AreaMask_80088ACC(EntA *);

s32 Mechanism_MoverPathStep_80141134(EntA *obj) {
    Node *node;
    RoomModel *bones;
    s32 denom;
    s16 fr;
    s16 x;
    s16 y;
    s16 z;
    s16 next;

    if (obj->unk22 < 0) {
        return 0;
    }

    node = &((Node *)D_800EC410_game.pathNodes)[obj->unk22];
    fr = obj->phase;
    denom = node->duration * 2;
    x = obj->baseX + fr * (node->x - obj->baseX) / denom;
    y = obj->baseY + fr * (node->y - obj->baseY) / denom;
    z = obj->baseZ + fr * (node->z - obj->baseZ) / denom;

    if (obj->model >= 0) {
        bones = D_800B4E24_roomModels;
        bones[obj->model].posX = x;
        bones[obj->model].posY = y;
        bones[obj->model].posZ = z;
    }

    obj->x = x;
    obj->y = y;
    obj->z = z;
    obj->areaMask = RoomObj_AreaMask_80088ACC(obj);
    obj->phase = obj->phase + 1;
    obj->unk32 = obj->unk32 + 1;

    if (obj->phase >= node->duration * 2) {
        obj->phase = 0;
        next = node->next;
        obj->unk22 = next;

        if (((Node *)D_800EC410_game.pathNodes)[next].duration <= 0) {
            obj->baseX = ((Node *)D_800EC410_game.pathNodes)[obj->unk22].x;
            obj->baseY = ((Node *)D_800EC410_game.pathNodes)[obj->unk22].y;
            obj->baseZ = ((Node *)D_800EC410_game.pathNodes)[obj->unk22].z;
            obj->unk22 = ((Node *)D_800EC410_game.pathNodes)[obj->unk22].next;
            obj->unk32 = 0;
        } else {
            obj->baseX = node->x;
            obj->baseY = node->y;
            obj->baseZ = node->z;
        }
    }

    return 0;
}
