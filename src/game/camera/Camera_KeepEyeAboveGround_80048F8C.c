#include "ctx.h"
#include "camera.h"

typedef struct Scratch {
    s8 unk0[0x18];
    u16 posX;                           // focus object's position x (s16): Player.posX or the radar target's posX
    u16 posY;                           // focus object's position y (s16): Player.posY (Camera_FocusSpike), or the radar target's posY, +0x180 when its height is negative (Camera_FocusRadarTarget)
    u16 posZ;                           // focus object's position z (s16): Player.posZ or the radar target's posZ
} Scratch;

typedef struct Vec3u16 {
    u16 x;
    u16 y;
    u16 z;
} Vec3u16;

extern void VectorNormalSS(Vec3u16 *arg0, Vec3u16 *arg1);
extern s16 Ground_GetHeight_80043420(s32 arg0, s32 arg1, s32 arg2);

void Camera_KeepEyeAboveGround_80048F8C(CameraActor *cam) {
    Scratch *sc;
    Vec3u16 dir;
    s32 ground;
    s32 top;

    sc = (Scratch *) 0x1F800000;
    dir.x = sc->posX - cam->eye.vx;
    dir.y = cam->eye.vy;
    dir.z = sc->posZ - cam->eye.vz;
    VectorNormalSS(&dir, &dir);
    ground = Ground_GetHeight_80043420(cam->eye.vx + ((s16) dir.x >> 5), cam->eye.vy, cam->eye.vz + ((s16) dir.z >> 5));
    top = ground - 0x80;
    if (top < cam->eye.vy && cam->eye.vy < ground + 0x110) {
        if ((s16) sc->posY < ground + 0x100) {
            cam->eye.vy = top;
        }

        if (cam->eye.vy < (s16) sc->posY - 0x400) {
            cam->eye.vy = sc->posY - 0x400;
        }
    }
}
