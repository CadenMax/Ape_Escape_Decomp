#include "ctx.h"
#include "camera.h"

typedef struct Scratch {
    s8 unk0[0x18];
    u16 unk18;
    u16 unk1A;
    u16 unk1C;
} Scratch;

typedef struct Vec3u16 {
    u16 x;
    u16 y;
    u16 z;
} Vec3u16;

extern void func_80030200(Vec3u16 *arg0, Vec3u16 *arg1);
extern s16 Ground_GetHeight_80043420(s32 arg0, s32 arg1, s32 arg2);

void Camera_KeepEyeAboveGround_80048F8C(CameraActor *cam) {
    Scratch *sc;
    Vec3u16 dir;
    s32 ground;
    s32 top;

    sc = (Scratch *) 0x1F800000;
    dir.x = sc->unk18 - cam->eye.vx;
    dir.y = cam->eye.vy;
    dir.z = sc->unk1C - cam->eye.vz;
    func_80030200(&dir, &dir);
    ground = Ground_GetHeight_80043420(cam->eye.vx + ((s16) dir.x >> 5), cam->eye.vy, cam->eye.vz + ((s16) dir.z >> 5));
    top = ground - 0x80;
    if (top < cam->eye.vy && cam->eye.vy < ground + 0x110) {
        if ((s16) sc->unk1A < ground + 0x100) {
            cam->eye.vy = top;
        }
        if (cam->eye.vy < (s16) sc->unk1A - 0x400) {
            cam->eye.vy = sc->unk1A - 0x400;
        }
    }
}
