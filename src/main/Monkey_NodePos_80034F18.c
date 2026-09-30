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

void Monkey_NodePos_80034F18(u16 arg0, VECTOR *arg1) {
    s16 sp10[3];
    s16 sp18;
    u16 sp1A;
    u16 sp1C;

    if (D_800B4DC0_monkeyNodes[arg0].unk0 & 0x400) {
        Monkey_NodeAttachment_80034B94((s16)arg0, &sp18, &sp1A, &sp1C);
        if (Zako_VertexPos_80034D50(sp18, sp1A, sp1C, sp10) != 0) {
            arg1->vx = sp10[0];
            arg1->vy = sp10[1];
            arg1->vz = sp10[2];
        } else {
            arg1->vx = 0;
            arg1->vy = 0;
            arg1->vz = 0;
        }
    } else if (D_800B4DC0_monkeyNodes[arg0].unk0 & 1) {
        arg1->vx = D_800B4DC0_monkeyNodes[arg0].unk4 + D_800EC410_game.roomObjs[D_800B4DC0_monkeyNodes[arg0].unk10].x;
        arg1->vy = D_800B4DC0_monkeyNodes[arg0].unk6 + D_800EC410_game.roomObjs[D_800B4DC0_monkeyNodes[arg0].unk10].y - D_800EC410_game.roomObjs[D_800B4DC0_monkeyNodes[arg0].unk10].sizeY;
        arg1->vz = D_800B4DC0_monkeyNodes[arg0].unk8 + D_800EC410_game.roomObjs[D_800B4DC0_monkeyNodes[arg0].unk10].z;
    } else {
        arg1->vx = D_800B4DC0_monkeyNodes[arg0].unk4;
        arg1->vy = D_800B4DC0_monkeyNodes[arg0].unk6;
        arg1->vz = D_800B4DC0_monkeyNodes[arg0].unk8;
    }
}
