#include "ctx.h"
#include "player.h"
#include "game.h"
#include "camera.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern CameraCtl D_800E6990_cameraCtl;
extern CameraActor *D_800B4E00_cameras;
extern Player D_800EC2A0_player;
extern Game D_800EC410_game;
extern void Camera_SetCurrent_80046DCC(s32);
extern s32 Camera_IsSpecterLandRide_8004A960(void);
extern s32 Camera_ResetFollowToEye_80049534(void);
extern void func_80030200(Vec3s *, Vec3s *);

void Camera_Select_80046E08(void) {
    Vec3s sp10;
    CameraActor *ent;
    CameraActor *other;
    s32 var_s1;
    s32 var_s2;
    s32 var_s3;
    u8 cur;

    var_s1 = D_800E6990_cameraCtl.followCam;
    var_s2 = 1;
    if (D_800E6990_cameraCtl.zoneCam != 0xFF) {
        var_s1 = D_800E6990_cameraCtl.zoneCam;
        var_s2 = 4;
        if (D_800B4E00_cameras[var_s1].zoneMode == 1) {
            var_s2 = 5;
        }
    }
    if (D_800E6990_cameraCtl.forceFollow != 0) {
        var_s1 = D_800E6990_cameraCtl.followCam;
        var_s2 = 1;
    }
    if (D_800E6990_cameraCtl.radarView == 1) {
        var_s1 = D_800E6990_cameraCtl.radarCam;
        var_s2 = 3;
    }
    if ((D_800E6990_cameraCtl.lookMode == 1 || D_800E6990_cameraCtl.slingshotAim == 1) && Camera_IsSpecterLandRide_8004A960() == 0) {
        var_s1 = D_800E6990_cameraCtl.lookCam;
        var_s2 = 2;
    }
    if (D_800E6990_cameraCtl.forced != 0) {
        var_s1 = D_800E6990_cameraCtl.zoneCam;
        var_s2 = 4;
    }

    cur = D_800E6990_cameraCtl.selIdx;
    if (cur == var_s1) {
        return;
    }
    var_s3 = 0;
    if (cur == D_800E6990_cameraCtl.lookCam || var_s1 == D_800E6990_cameraCtl.lookCam) {
        var_s3 = 2;
    } else if (var_s2 == 3 || D_800E6990_cameraCtl.selKind == 3) {
        var_s3 = 3;
    } else if (var_s2 == 5) {
        other = &D_800B4E00_cameras[cur];
        ent = &D_800B4E00_cameras[var_s1];
        if (ent->snap != 0) {
            var_s3 = 3;
        } else {
            sp10.x = D_800EC2A0_player.posX - other->eye.vx;
            sp10.y = 0;
            sp10.z = D_800EC2A0_player.posZ - other->eye.vz;
            func_80030200(&sp10, &sp10);
            if (ent->ofs.vx * sp10.x + ent->ofs.vz * sp10.z < 0) {
                return;
            }
        }
    } else if (var_s2 == 1 && (u8)(D_800E6990_cameraCtl.selKind - 4) < 2) {
        var_s3 = 1;
        Camera_ResetFollowToEye_80049534();
    }

    D_800E6990_cameraCtl.blend = 0x80;
    D_800E6990_cameraCtl.blendMode = var_s3;
    if (var_s2 == 4 && D_800E6990_cameraCtl.forced != 0) {
        D_800E6990_cameraCtl.blend = 0;
    }
    D_800E6990_cameraCtl.fromEye = D_800EC410_game.cameraEye;
    D_800E6990_cameraCtl.fromAt = D_800EC410_game.cameraAt;
    D_800E6990_cameraCtl.selIdx = var_s1;
    D_800E6990_cameraCtl.selKind = var_s2;
    Camera_SetCurrent_80046DCC(var_s1);
}
