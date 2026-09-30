#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s32 unk14;
} StructB4DC0;

extern StructB4DC0 *D_800B4DC0_monkeyNodes;
extern Game D_800EC410_game;

extern void Monkey_NodeAttachment_80034B94(s16 arg0, s16 *arg1, u16 *arg2, u16 *arg3);
extern s32 Zako_VertexPos_80034D50(s32 arg0, s32 arg1, s32 arg2, s16 *arg3);

void Monkey_NodePos_80034F18(u16 node, VECTOR *out) {
    s16 vtx[3];
    s16 zako;
    u16 bone;
    u16 vertex;

    if (D_800B4DC0_monkeyNodes[node].unk0 & 0x400) {
        Monkey_NodeAttachment_80034B94((s16)node, &zako, &bone, &vertex);
        if (Zako_VertexPos_80034D50(zako, bone, vertex, vtx) != 0) {
            out->vx = vtx[0];
            out->vy = vtx[1];
            out->vz = vtx[2];
        } else {
            out->vx = 0;
            out->vy = 0;
            out->vz = 0;
        }
    } else if (D_800B4DC0_monkeyNodes[node].unk0 & 1) {
        out->vx = D_800B4DC0_monkeyNodes[node].unk4 + D_800EC410_game.roomObjs[D_800B4DC0_monkeyNodes[node].unk10].x;
        out->vy = D_800B4DC0_monkeyNodes[node].unk6 + D_800EC410_game.roomObjs[D_800B4DC0_monkeyNodes[node].unk10].y - D_800EC410_game.roomObjs[D_800B4DC0_monkeyNodes[node].unk10].sizeY;
        out->vz = D_800B4DC0_monkeyNodes[node].unk8 + D_800EC410_game.roomObjs[D_800B4DC0_monkeyNodes[node].unk10].z;
    } else {
        out->vx = D_800B4DC0_monkeyNodes[node].unk4;
        out->vy = D_800B4DC0_monkeyNodes[node].unk6;
        out->vz = D_800B4DC0_monkeyNodes[node].unk8;
    }
}
