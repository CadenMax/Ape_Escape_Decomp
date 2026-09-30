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

void Camera_PlaceBehindSpike_80048D30(CameraActor *arg0, Vec3s16 *arg1, s32 arg2) {
    arg0->at.vx = arg1->vx;
    arg0->at.vy = arg1->vy + arg0->atOfsY;
    arg0->at.vz = arg1->vz;
    arg0->eye.vx = arg1->vx - ((D_800EC2A0_player.dir.vx * arg2) >> 12);
    arg0->eye.vy = arg1->vy + arg0->eyeOfsY;
    arg0->eye.vz = arg1->vz - ((D_800EC2A0_player.dir.vz * arg2) >> 12);
    arg0->yaw = Math_AngleXZ_80046360(-D_800EC2A0_player.dir.vx, -D_800EC2A0_player.dir.vz);
}
