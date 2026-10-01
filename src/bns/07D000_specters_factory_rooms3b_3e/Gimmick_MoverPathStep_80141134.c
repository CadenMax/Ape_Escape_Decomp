#include "ctx.h"
#include "roommodel.h"
#include "game.h"

typedef struct EntA {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s8 pad6[6];
    s16 unkC;
    s16 unkE;
    s8 pad10[0x10];
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s8 pad2A[8];
    s16 unk32;
    s8 pad34[4];
} EntA;

typedef struct Node {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s8 pad6[6];
    s16 unkC;
    u16 unkE;
} Node;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern s32 RoomObj_AreaMask_80088ACC(EntA *);

s32 Gimmick_MoverPathStep_80141134(EntA *obj) {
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
    fr = obj->unkC;
    denom = node->unkC * 2;
    x = obj->unk24 + fr * (node->unk0 - obj->unk24) / denom;
    y = obj->unk26 + fr * (node->unk2 - obj->unk26) / denom;
    z = obj->unk28 + fr * (node->unk4 - obj->unk28) / denom;

    if (obj->unkE >= 0) {
        bones = D_800B4E24_roomModels;
        bones[obj->unkE].posX = x;
        bones[obj->unkE].posY = y;
        bones[obj->unkE].posZ = z;
    }

    obj->unk0 = x;
    obj->unk2 = y;
    obj->unk4 = z;
    obj->unk20 = RoomObj_AreaMask_80088ACC(obj);
    obj->unkC = obj->unkC + 1;
    obj->unk32 = obj->unk32 + 1;

    if (obj->unkC >= node->unkC * 2) {
        obj->unkC = 0;
        next = node->unkE;
        obj->unk22 = next;
        if (((Node *)D_800EC410_game.pathNodes)[next].unkC <= 0) {
            obj->unk24 = ((Node *)D_800EC410_game.pathNodes)[obj->unk22].unk0;
            obj->unk26 = ((Node *)D_800EC410_game.pathNodes)[obj->unk22].unk2;
            obj->unk28 = ((Node *)D_800EC410_game.pathNodes)[obj->unk22].unk4;
            obj->unk22 = ((Node *)D_800EC410_game.pathNodes)[obj->unk22].unkE;
            obj->unk32 = 0;
        } else {
            obj->unk24 = node->unk0;
            obj->unk26 = node->unk2;
            obj->unk28 = node->unk4;
        }
    }
    return 0;
}
