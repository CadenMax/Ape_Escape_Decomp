#include "ctx.h"
#include "player.h"
#include "game.h"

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

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern Player D_800EC2A0_player;
extern Game D_800EC410_game;
extern u8 D_800E9D20_boneMats[];

extern s16 Ground_GetHeight_80043420(s32 arg0, s32 arg1, s32 arg2);
extern void Collision_Set_80071EA4(s32, void *, void *);
extern void Room_GetEntrance_80010C3C(u16 arg0, u16 arg1, Struct80010C3C *arg2);
extern void VectorNormalSS(Vec3s *, Vec3s *);
extern void Camera_InitRoom_80047774(void);

s32 Player_PlaceAtEntrance_80032BDC(void) {
    Struct80010C3C entrance;
    Vec3s dir;
    s16 temp;

    Room_GetEntrance_80010C3C(D_800EC410_game.room, D_800EC410_game.entrance, &entrance);
    D_800EC410_game.cameraEye.vx = entrance.eyeX;
    D_800EC410_game.cameraEye.vy = entrance.eyeY;
    D_800EC410_game.cameraEye.vz = entrance.eyeZ;
    D_800EC410_game.cameraAt.vx = entrance.x;
    D_800EC410_game.cameraAt.vy = entrance.y;
    D_800EC410_game.cameraAt.vz = entrance.z;
    D_800EC2A0_player.rootTrans[0] = D_800EC2A0_player.posX = entrance.x;
    D_800EC2A0_player.rootTrans[2] = D_800EC2A0_player.posZ = entrance.z;
    temp = Ground_GetHeight_80043420(entrance.x, entrance.y, entrance.z);
    D_800EC2A0_player.rootTrans[1] = temp;
    D_800EC2A0_player.groundY = temp;
    D_800EC2A0_player.posY = temp;
    D_800EC2A0_player.radius = 0x40;
    D_800EC2A0_player.attack = 1;
    D_800EC2A0_player.animFrame = 0;
    D_800EC2A0_player.state = 0;
    D_800EC2A0_player.blendTimer = 0;
    D_800EC2A0_player.stateFlags = 0;
    D_800EC2A0_player.moveX = 0;
    D_800EC2A0_player.moveY = 0;
    D_800EC2A0_player.moveZ = 0;
    D_800EC2A0_player.prevVelX = 0;
    D_800EC2A0_player.prevVelZ = 0;
    D_800EC2A0_player.accelX = 0;
    D_800EC2A0_player.accelZ = 0;
    D_800EC2A0_player.collFlags = 0x200;
    D_800EC2A0_player.floorObj = -1;
    D_800EC2A0_player.envMapDraw = 0;
    D_800EC2A0_player.animData = D_800EC410_game.playerAnim;
    dir.x = entrance.dirX;
    dir.y = entrance.dirY;
    dir.z = entrance.dirZ;
    VectorNormalSS(&dir, &dir);
    D_800EC2A0_player.yAxis.vy = 0x1000;
    D_800EC2A0_player.yAxis.vx = 0;
    D_800EC2A0_player.yAxis.vz = 0;
    D_800EC2A0_player.boneMats = (s32)D_800E9D20_boneMats;
    D_800EC2A0_player.dir.vx = dir.x;
    D_800EC2A0_player.dir.vy = dir.y;
    D_800EC2A0_player.dir.vz = dir.z;
    Collision_Set_80071EA4(1, &D_800EC2A0_player.posX, &D_800EC2A0_player);
    Camera_InitRoom_80047774();
    return 0;
}
