#include "ctx.h"
#include "player.h"
#include "game.h"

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
extern void func_80030200(Vec3s *, Vec3s *);
extern void Camera_InitRoom_80047774(void);

s32 Player_PlaceAtEntrance_80032BDC(void) {
    Struct80010C3C entrance;
    Vec3s dir;
    s16 temp;

    Room_GetEntrance_80010C3C(D_800EC410_game.room, D_800EC410_game.entrance, &entrance);
    D_800EC410_game.cameraEye.vx = entrance.unkC;
    D_800EC410_game.cameraEye.vy = entrance.unk10;
    D_800EC410_game.cameraEye.vz = entrance.unk14;
    D_800EC410_game.cameraAt.vx = entrance.unk0;
    D_800EC410_game.cameraAt.vy = entrance.unk4;
    D_800EC410_game.cameraAt.vz = entrance.unk8;
    D_800EC2A0_player.rootTrans[0] = D_800EC2A0_player.posX = entrance.unk0;
    D_800EC2A0_player.rootTrans[2] = D_800EC2A0_player.posZ = entrance.unk8;
    temp = Ground_GetHeight_80043420(entrance.unk0, entrance.unk4, entrance.unk8);
    D_800EC2A0_player.rootTrans[1] = temp;
    D_800EC2A0_player.groundY = temp;
    D_800EC2A0_player.posY = temp;
    D_800EC2A0_player.radius = 0x40;
    D_800EC2A0_player.unk48 = 1;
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
    D_800EC2A0_player.unk102 = 0;
    D_800EC2A0_player.animData = D_800EC410_game.playerAnim;
    dir.x = entrance.unk18;
    dir.y = entrance.unk1C;
    dir.z = entrance.unk20;
    func_80030200(&dir, &dir);
    D_800EC2A0_player.up.vy = 0x1000;
    D_800EC2A0_player.up.vx = 0;
    D_800EC2A0_player.up.vz = 0;
    D_800EC2A0_player.boneMats = (s32)D_800E9D20_boneMats;
    D_800EC2A0_player.dir.vx = dir.x;
    D_800EC2A0_player.dir.vy = dir.y;
    D_800EC2A0_player.dir.vz = dir.z;
    Collision_Set_80071EA4(1, &D_800EC2A0_player.posX, &D_800EC2A0_player);
    Camera_InitRoom_80047774();
    return 0;
}
