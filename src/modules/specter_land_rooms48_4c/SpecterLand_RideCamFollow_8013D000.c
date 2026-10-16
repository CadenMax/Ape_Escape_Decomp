#include "ctx.h"

typedef struct {
    s16 x, y, z;
    s16 rx, ry, rz;
} Obj;

typedef struct {
    s16 unk0;
    s16 unk2;                           // RoomObj.unk34 of the ride (RideGetNode returns &unk32); half of it is added to the eye target y. In this module only SpecterLand_RideInit_8013FC00 writes it (0), and it stays 0 over full rides in rooms 0x49 and 0x4A (no RoomObj_LinkTrigger_8008BA60 call) (seen in PCSX-Redux, in-game tests round 14)
} Obj2;

typedef struct {
    u8 pad0[0x1A];
    SVECTOR prevDir;                    // 0x1A (CameraActor.lastFocusX..Z slot) last frame's view direction d; the cross product with this frame's gives the roll term
    u8 pad22[0x2C - 0x22];
    s32 roll;                           // 0x2C CameraActor.roll: eased turn term, clamped +-0x2BC
    u8 pad30[0x40 - 0x30];
    s32 yaw;                            // 0x40 CameraActor.yaw (Math_AngleXZ of the node angle, mod 0x1000)
} Cam;

typedef struct {
    s16 eyeTargetX, eyeTargetY, eyeTargetZ, pad0; // eye target (scratchpad 0x1F800000, eased toward by Camera_EaseEye_80047484)
    s16 atTargetX, atTargetY, atTargetZ, pad1; // look-at target (scratchpad 0x1F800008, eased toward by Camera_EaseAt_80047578)
} Scr;

extern void SpecterLand_RideGetNode_8013FA8C(Obj **, Obj2 **);
extern s32 VectorNormalSS(SVECTOR *, SVECTOR *);
extern s32 Math_AngleXZ_80046360(s32, s32);
extern void RotMatrixZYX(SVECTOR *, MATRIX *);
extern void Matrix_RotateY_80014770(s32, MATRIX *);
extern void ApplyMatrixSV(MATRIX *, SVECTOR *, SVECTOR *);
extern void Camera_EaseAt_80047578(Cam *, s32, s32, s32);
extern void Camera_EaseEye_80047484(Cam *, s32, s32, s32);

// Follow camera while riding (Game.playerMode == 2 in rooms 0x48-0x4C, Camera_IsSpecterLandRide_8004A960; called from Camera_UpdateFollow_800482E0): eases the look-at point toward d/4 ahead of the ride's current path node (0x12C up) and the eye toward d/3 behind it (0x226 up), d being the node's rotated direction; the roll eases with the turn, clamped +-0x2BC.
void SpecterLand_RideCamFollow_8013D000(Cam *cam) {
    Scr *sc = (Scr *)0x1F800000;
    SVECTOR v;
    SVECTOR ang;
    SVECTOR d;
    MATRIX m;
    Obj *a;
    Obj2 *b;
    s32 t;
    s32 x;

    SpecterLand_RideGetNode_8013FA8C(&a, &b);
    v.vx = a->rx;
    v.vy = a->ry;
    v.vz = a->rz;
    VectorNormalSS(&v, &v);
    t = Math_AngleXZ_80046360(-a->rx, -a->rz) + 0x1000;
    cam->yaw = t % 0x1000;
    ang.vx = -(a->rx << 12) / 36000;
    ang.vy = -(a->ry << 12) / 36000;
    ang.vz = -(a->rz << 12) / 36000;
    RotMatrixZYX(&ang, &m);
    Matrix_RotateY_80014770(0x400, &m);
    d.vx = 0;
    d.vy = 0;
    d.vz = -0x1000;
    ApplyMatrixSV(&m, &d, &d);
    sc->atTargetX = a->x + d.vx / 4;
    sc->atTargetY = a->y + d.vy / 3 - 0x12C;
    sc->atTargetZ = a->z + d.vz / 4;
    Camera_EaseAt_80047578(cam, 4, 2, 4);
    sc->eyeTargetX = a->x - d.vx / 3;
    sc->eyeTargetY = a->y - d.vy / 3 - 0x226;
    sc->eyeTargetY += b->unk2 / 2;
    sc->eyeTargetZ = a->z - d.vz / 3;
    Camera_EaseEye_80047484(cam, 2, 4, 2);
    x = -((d.vz * cam->prevDir.vx - d.vx * cam->prevDir.vz) >> 12) / 8;
    x = (x < -10) ? -10 : (x > 10) ? 10 : x;
    cam->roll = cam->roll * 7 / 8 + x;
    cam->roll = (cam->roll < -0x2BC) ? -0x2BC : (cam->roll > 0x2BC) ? 0x2BC : cam->roll;
    cam->prevDir = d;
}
