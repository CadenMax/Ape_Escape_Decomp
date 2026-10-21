#include "ctx.h"
#include "player.h"
#include "game.h"
#include "pad.h"
#include "camera.h"

typedef struct {
    u16 eyeTargetX;                     // eye x target
    u16 eyeTargetY;                     // eye y target
    u16 eyeTargetZ;                     // eye z target
    u16 unk6;
    u16 atTargetX;                      // look-at x target
    u16 atTargetY;                      // look-at y target
    u16 atTargetZ;                      // look-at z target
    u16 unkE;
    u16 focusX;                         // scratchpad focus (start of the SVECTOR)
    u8 pad12[8];
    u16 posY;                           // focus object's position y (s16): Player.posY (Camera_FocusSpike), or the radar target's posY, +0x180 when its height is negative (Camera_FocusRadarTarget)
} Scratch;

extern CameraCtl D_800E6990_cameraCtl;
extern Pad D_800E53E0_pad;
extern Player D_800EC2A0_player;
extern Game D_800EC410_game;
extern CameraActor *D_800B4E00_cameras;

extern void Matrix_Identity_8004639C(MATRIX *);
extern void Camera_PlaceBehindSpike_80048D30(CameraActor *, u16 *, s32);
extern void Camera_CallVehicleHook_8004B5B0(s32, CameraActor *);
extern void Camera_EaseAt_80047578(CameraActor *, s32, s32, s32);
extern void Camera_EaseEye_80047484(CameraActor *, s32, s32, s32);
extern void RotMatrixY(s32, MATRIX *);
extern void ApplyMatrixSV(MATRIX *, SVECTOR *, SVECTOR *);
extern void VectorNormalSS(SVECTOR *, SVECTOR *);
extern void Slingshot_AimMarker_8004AF98(CameraActor *);

void Camera_FirstPerson_8004ACA4(CameraActor *actor) {
    MATRIX mat;
    Scratch *sp = (Scratch *)0x1F800000;
    s32 yOfs;
    s32 angle;
    s32 rot;
    s32 pitch;
    s16 limit;
    s16 temp;

    if (D_800E6990_cameraCtl.slingshotAim == 1) {
        D_800E6990_cameraCtl.lookMode = 0;
    }

    if (D_800E6990_cameraCtl.curType != 2) {
        Camera_PlaceBehindSpike_80048D30(actor, &sp->focusX, actor->dist);
        actor->at.vy = sp->posY - 0x12C;
        actor->eye.vy = sp->posY - 0x12C;
        actor->dist = (actor->dist + 0xE00) / 8;
        return;
    }

    yOfs = 0;

    if ((D_800EC2A0_player.stateFlags & 0xF0) == 0x80) {
        yOfs = 0x50;
    }

    angle = D_800E53E0_pad.stick.b[2] / 4;

    if (D_800E53E0_pad.held & 0x8000) {
        angle -= 0x18;
    }

    rot = angle;

    if (D_800E53E0_pad.held & 0x2000) {
        rot += 0x18;
    }

    Matrix_Identity_8004639C(&mat);
    RotMatrixY(rot, &mat);
    ApplyMatrixSV(&mat, &D_800EC2A0_player.dir, &D_800EC2A0_player.dir);
    VectorNormalSS(&D_800EC2A0_player.dir, &D_800EC2A0_player.dir);

    temp = D_800EC2A0_player.posX + D_800EC2A0_player.dir.vx / 2;
    actor->at.vx = temp;
    sp->atTargetX = temp;

    temp = D_800EC2A0_player.posZ + D_800EC2A0_player.dir.vz / 2;
    actor->at.vz = temp;
    sp->atTargetZ = temp;

    pitch = actor->at.vy + D_800E53E0_pad.stick.b[3] * 2;

    if (D_800E53E0_pad.held & 0x1000) {
        pitch += 0x100;
    }

    if (D_800E53E0_pad.held & 0x4000) {
        pitch -= 0x100;
    }

    sp->atTargetY = pitch;

    limit = actor->eye.vy + 0x400;

    if (D_800E6990_cameraCtl.slingshotAim != 1) {
        limit = actor->eye.vy + 0x734;
    }

    if (limit < (s16)sp->atTargetY) {
        sp->atTargetY = limit;
    }

    if ((s16)sp->atTargetY < actor->eye.vy - 0xABC) {
        sp->atTargetY = actor->eye.vy - 0xABC;
    }

    sp->eyeTargetX = D_800EC2A0_player.posX;
    sp->eyeTargetY = D_800EC2A0_player.posY + (yOfs - 0xC8);
    sp->eyeTargetZ = D_800EC2A0_player.posZ;
    Camera_EaseAt_80047578(actor, 4, 3, 4);
    Camera_EaseEye_80047484(actor, 4, 3, 4);

    D_800E6990_cameraCtl.unk33 = 0;
    Camera_PlaceBehindSpike_80048D30(&D_800B4E00_cameras[D_800E6990_cameraCtl.followCam], &sp->focusX, 0x333);

    if (D_800EC410_game.playerMode == 1) {
        Camera_CallVehicleHook_8004B5B0(2, actor);
        return;
    }

    if (D_800E6990_cameraCtl.slingshotAim == 1) {
        Slingshot_AimMarker_8004AF98(actor);
    }
}
