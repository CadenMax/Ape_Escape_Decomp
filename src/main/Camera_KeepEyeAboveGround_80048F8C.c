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

void Camera_KeepEyeAboveGround_80048F8C(CameraActor *arg0) {
    Scratch *sc;
    Vec3u16 sp;
    s32 temp;
    s32 val;

    sc = (Scratch *) 0x1F800000;
    sp.x = sc->unk18 - arg0->eye.vx;
    sp.y = arg0->eye.vy;
    sp.z = sc->unk1C - arg0->eye.vz;
    func_80030200(&sp, &sp);
    temp = Ground_GetHeight_80043420(arg0->eye.vx + ((s16) sp.x >> 5), arg0->eye.vy, arg0->eye.vz + ((s16) sp.z >> 5));
    val = temp - 0x80;
    if (val < arg0->eye.vy && arg0->eye.vy < temp + 0x110) {
        if ((s16) sc->unk1A < temp + 0x100) {
            arg0->eye.vy = val;
        }
        if (arg0->eye.vy < (s16) sc->unk1A - 0x400) {
            arg0->eye.vy = sc->unk1A - 0x400;
        }
    }
}
