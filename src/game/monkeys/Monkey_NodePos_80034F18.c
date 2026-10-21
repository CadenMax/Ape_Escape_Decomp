#include "ctx.h"
#include "monkey.h"
#include "game.h"
#include "roomobj.h"

extern MonkeyNode *D_800B4DC0_monkeyNodes;
extern Game D_800EC410_game;

extern void Monkey_NodeAttachment_80034B94(s16 arg0, s16 *arg1, u16 *arg2, u16 *arg3);
extern s32 Zako_VertexPos_80034D50(s32 arg0, s32 arg1, s32 arg2, s16 *arg3);

void Monkey_NodePos_80034F18(u16 node, VECTOR *out) {
    s16 vtx[3];
    s16 zako;
    u16 bone;
    u16 vertex;

    if (D_800B4DC0_monkeyNodes[node].flags & 0x400) {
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
    } else if (D_800B4DC0_monkeyNodes[node].flags & 1) {
        out->vx = D_800B4DC0_monkeyNodes[node].x + D_800EC410_game.roomObjs[D_800B4DC0_monkeyNodes[node].param].x;
        out->vy = D_800B4DC0_monkeyNodes[node].y + D_800EC410_game.roomObjs[D_800B4DC0_monkeyNodes[node].param].y - D_800EC410_game.roomObjs[D_800B4DC0_monkeyNodes[node].param].sizeY;
        out->vz = D_800B4DC0_monkeyNodes[node].z + D_800EC410_game.roomObjs[D_800B4DC0_monkeyNodes[node].param].z;
    } else {
        out->vx = D_800B4DC0_monkeyNodes[node].x;
        out->vy = D_800B4DC0_monkeyNodes[node].y;
        out->vz = D_800B4DC0_monkeyNodes[node].z;
    }
}
