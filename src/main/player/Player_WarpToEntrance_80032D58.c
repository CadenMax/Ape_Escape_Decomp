#include "ctx.h"
#include "player.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
} Struct80010C3C;

extern Player D_800EC2A0_player;
extern void Room_GetEntrance_80010C3C(s16 arg0, s16 arg1, Struct80010C3C *arg2);
extern s16 Ground_GetHeight_80043420(s32 arg0, s32 arg1, s32 arg2);
extern void func_80030200(SVECTOR *arg0, SVECTOR *arg1);

s32 Player_WarpToEntrance_80032D58(s16 dirSign, s16 room, s16 entrance) {
    Struct80010C3C info;
    SVECTOR dir;
    s32 x;
    s32 z;
    s32 temp;

    if (room == 0x3D) {
        entrance = 0;
    }
    Room_GetEntrance_80010C3C(room, entrance, &info);
    x = info.unk0;
    z = info.unk8;
    D_800EC2A0_player.posX = x;
    D_800EC2A0_player.rootTrans[0] = x;
    D_800EC2A0_player.posZ = z;
    D_800EC2A0_player.rootTrans[2] = z;
    temp = Ground_GetHeight_80043420(x, info.unk4, z);
    D_800EC2A0_player.posY = temp;
    D_800EC2A0_player.rootTrans[1] = temp;
    D_800EC2A0_player.groundY = temp;
    dir.vx = dirSign * info.unk18;
    dir.vy = dirSign * info.unk1C;
    dir.vz = dirSign * info.unk20;
    func_80030200(&dir, &dir);
    D_800EC2A0_player.dir.vx = dir.vx;
    D_800EC2A0_player.dir.vy = dir.vy;
    D_800EC2A0_player.dir.vz = dir.vz;
    return 0;
}
