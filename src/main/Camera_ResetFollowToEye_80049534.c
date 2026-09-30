#include "ctx.h"
#include "camera.h"
#include "player.h"
#include "game.h"

typedef struct {
    u16 x;
    u16 y;
    u16 z;
    u16 w;
} UnkVec4;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} UnkVec4s;

extern u8 D_800E69A8_camFollowCam;
extern CameraActor *D_800B4E00_cameras;
extern Player D_800EC2A0_player;
extern Game D_800EC410_game;

extern s32 func_80030200(UnkVec4s *arg0, UnkVec4s *arg1);
extern s32 Math_AngleXZ_80046360(s32 arg0, s32 arg1);

void Camera_ResetFollowToEye_80049534(void) {
    UnkVec4s sp10;
    CameraActor *p;

    p = &D_800B4E00_cameras[D_800E69A8_camFollowCam];
    p->snap = 1;
    p->recenterTimer = 0;
    p->eye = D_800EC410_game.cameraEye;
    p->stillFrames = 0;
    p->dist = 0x460;
    p->baseDist = 0x460;
    sp10.x = D_800EC2A0_player.posX - p->eye.vx;
    sp10.y = 0;
    sp10.z = D_800EC2A0_player.posZ - p->eye.vz;
    func_80030200(&sp10, &sp10);
    p->yaw = Math_AngleXZ_80046360(-sp10.x, -sp10.z);
}
