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

extern s32 VectorNormalSS(UnkVec4s *arg0, UnkVec4s *arg1);
extern s32 Math_AngleXZ_80046360(s32 arg0, s32 arg1);

void Camera_ResetFollowToEye_80049534(void) {
    UnkVec4s dir;
    CameraActor *cam;

    cam = &D_800B4E00_cameras[D_800E69A8_camFollowCam];
    cam->snap = 1;
    cam->recenterTimer = 0;
    cam->eye = D_800EC410_game.cameraEye;
    cam->stillFrames = 0;
    cam->dist = 0x460;
    cam->baseDist = 0x460;
    dir.x = D_800EC2A0_player.posX - cam->eye.vx;
    dir.y = 0;
    dir.z = D_800EC2A0_player.posZ - cam->eye.vz;
    VectorNormalSS(&dir, &dir);
    cam->yaw = Math_AngleXZ_80046360(-dir.x, -dir.z);
}
