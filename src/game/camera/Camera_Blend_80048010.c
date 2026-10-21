#include "ctx.h"
#include "camera.h"
#include "game.h"

extern CameraCtl D_800E6990_cameraCtl;
extern Game D_800EC410_game;

void Camera_Blend_80048010(void) {
    CameraActor *th;
    SVECTOR a;
    SVECTOR b;
    s32 t;
    s32 inv;

    th = D_800E6990_cameraCtl.cur;

    if (D_800E6990_cameraCtl.blend == 0) {
        D_800EC410_game.cameraEye = th->eye;
        D_800EC410_game.cameraAt = th->at;
        return;
    }

    switch (D_800E6990_cameraCtl.blendMode) {
    case 0:
    default:
        if (D_800E6990_cameraCtl.blend < 0x20) {
            D_800E6990_cameraCtl.blend -= 1;
        } else {
            D_800E6990_cameraCtl.blend -= 3;
        }
        break;
    case 1:
        if (D_800E6990_cameraCtl.blend < 0x30) {
            D_800E6990_cameraCtl.blend = D_800E6990_cameraCtl.blend * 7 / 8;
        } else {
            D_800E6990_cameraCtl.blend -= 8;
        }
        break;
    case 2:
        D_800E6990_cameraCtl.blend = D_800E6990_cameraCtl.blend * 3 / 4;
        break;
    case 3:
        D_800E6990_cameraCtl.blend = 0;
        break;
    }

    a = th->eye;
    b = th->at;
    t = D_800E6990_cameraCtl.blend;
    inv = 0x80 - t;
    D_800EC410_game.cameraEye.vx = (D_800E6990_cameraCtl.fromEye.vx * t + a.vx * inv) / 128;
    D_800EC410_game.cameraEye.vy = (D_800E6990_cameraCtl.fromEye.vy * t + a.vy * inv) / 128;
    D_800EC410_game.cameraEye.vz = (D_800E6990_cameraCtl.fromEye.vz * t + a.vz * inv) / 128;
    D_800EC410_game.cameraAt.vx = (D_800E6990_cameraCtl.fromAt.vx * t + b.vx * inv) / 128;
    D_800EC410_game.cameraAt.vy = (D_800E6990_cameraCtl.fromAt.vy * t + b.vy * inv) / 128;
    D_800EC410_game.cameraAt.vz = (D_800E6990_cameraCtl.fromAt.vz * t + b.vz * inv) / 128;
}
