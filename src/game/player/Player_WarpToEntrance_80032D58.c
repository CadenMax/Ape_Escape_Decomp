#include "ctx.h"
#include "player.h"

typedef struct {
    s32 x;                              // 0x00 position x (Spike, Game.cameraAt)
    s32 y;                              // 0x04 position y (ground probe height)
    s32 z;                              // 0x08 position z
    s32 eyeX;                           // 0x0C camera eye x (Game.cameraEye)
    s32 eyeY;                           // 0x10 camera eye y
    s32 eyeZ;                           // 0x14 camera eye z
    s32 dirX;                           // 0x18 facing x (normalised into Player.dir)
    s32 dirY;                           // 0x1C facing y
    s32 dirZ;                           // 0x20 facing z
    s32 unk24;
} Struct80010C3C;

extern Player D_800EC2A0_player;
extern void Room_GetEntrance_80010C3C(s16 arg0, s16 arg1, Struct80010C3C *arg2);
extern s16 Ground_GetHeight_80043420(s32 arg0, s32 arg1, s32 arg2);
extern void VectorNormalSS(SVECTOR *arg0, SVECTOR *arg1);

s32 Player_WarpToEntrance_80032D58(s16 dirSign, s16 room, s16 entrance) {
    Struct80010C3C info;
    SVECTOR dir;
    s32 x;
    s32 z;
    s32 temp;

    // room matters only here: Room_GetEntrance ignores its room argument
    if (room == 0x3D) {
        entrance = 0;
    }

    Room_GetEntrance_80010C3C(room, entrance, &info);
    x = info.x;
    z = info.z;
    D_800EC2A0_player.posX = x;
    D_800EC2A0_player.rootTrans[0] = x;
    D_800EC2A0_player.posZ = z;
    D_800EC2A0_player.rootTrans[2] = z;
    temp = Ground_GetHeight_80043420(x, info.y, z);
    D_800EC2A0_player.posY = temp;
    D_800EC2A0_player.rootTrans[1] = temp;
    D_800EC2A0_player.groundY = temp;
    dir.vx = dirSign * info.dirX;
    dir.vy = dirSign * info.dirY;
    dir.vz = dirSign * info.dirZ;
    VectorNormalSS(&dir, &dir);
    D_800EC2A0_player.dir.vx = dir.vx;
    D_800EC2A0_player.dir.vy = dir.vy;
    D_800EC2A0_player.dir.vz = dir.vz;
    return 0;
}
