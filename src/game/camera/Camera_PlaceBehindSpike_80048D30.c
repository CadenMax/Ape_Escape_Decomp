#include "ctx.h"
#include "player.h"
#include "camera.h"

typedef struct Vec3s16 {
    s16 vx;
    s16 vy;
    s16 vz;
} Vec3s16;

extern Player D_800EC2A0_player;
extern s32 Math_AngleXZ_80046360(s32 arg0, s32 arg1);

void Camera_PlaceBehindSpike_80048D30(CameraActor *cam, Vec3s16 *focus, s32 dist) {
    cam->at.vx = focus->vx;
    cam->at.vy = focus->vy + cam->atOfsY;
    cam->at.vz = focus->vz;
    cam->eye.vx = focus->vx - ((D_800EC2A0_player.dir.vx * dist) >> 12);
    cam->eye.vy = focus->vy + cam->eyeOfsY;
    cam->eye.vz = focus->vz - ((D_800EC2A0_player.dir.vz * dist) >> 12);
    cam->yaw = Math_AngleXZ_80046360(-D_800EC2A0_player.dir.vx, -D_800EC2A0_player.dir.vz);
}
