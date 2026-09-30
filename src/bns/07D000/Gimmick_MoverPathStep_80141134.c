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

s32 Gimmick_MoverPathStep_80141134(EntA *arg0) {
    Node *node;
    RoomModel *bones;
    s32 denom;
    s16 fr;
    s16 x;
    s16 y;
    s16 z;
    s16 idx;

    if (arg0->unk22 < 0) {
        return 0;
    }

    node = &((Node *)D_800EC410_game.pathNodes)[arg0->unk22];
    fr = arg0->unkC;
    denom = node->unkC * 2;
    x = arg0->unk24 + fr * (node->unk0 - arg0->unk24) / denom;
    y = arg0->unk26 + fr * (node->unk2 - arg0->unk26) / denom;
    z = arg0->unk28 + fr * (node->unk4 - arg0->unk28) / denom;

    if (arg0->unkE >= 0) {
        bones = D_800B4E24_roomModels;
        bones[arg0->unkE].posX = x;
        bones[arg0->unkE].posY = y;
        bones[arg0->unkE].posZ = z;
    }

    arg0->unk0 = x;
    arg0->unk2 = y;
    arg0->unk4 = z;
    arg0->unk20 = RoomObj_AreaMask_80088ACC(arg0);
    arg0->unkC = arg0->unkC + 1;
    arg0->unk32 = arg0->unk32 + 1;

    if (arg0->unkC >= node->unkC * 2) {
        arg0->unkC = 0;
        idx = node->unkE;
        arg0->unk22 = idx;
        if (((Node *)D_800EC410_game.pathNodes)[idx].unkC <= 0) {
            arg0->unk24 = ((Node *)D_800EC410_game.pathNodes)[arg0->unk22].unk0;
            arg0->unk26 = ((Node *)D_800EC410_game.pathNodes)[arg0->unk22].unk2;
            arg0->unk28 = ((Node *)D_800EC410_game.pathNodes)[arg0->unk22].unk4;
            arg0->unk22 = ((Node *)D_800EC410_game.pathNodes)[arg0->unk22].unkE;
            arg0->unk32 = 0;
        } else {
            arg0->unk24 = node->unk0;
            arg0->unk26 = node->unk2;
            arg0->unk28 = node->unk4;
        }
    }
    return 0;
}
