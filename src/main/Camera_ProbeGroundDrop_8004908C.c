#include "ctx.h"
#include "camera.h"

typedef struct Scratch8004908C {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Scratch8004908C;

extern s32 func_80030200(SVECTOR *arg0, SVECTOR *arg1);
extern s32 func_800303E0(s32 arg0);
extern s16 Ground_GetHeight_80043420(s32 arg0, s32 arg1, s32 arg2);

// // Probes the ground between the eye and the focus (Ground_GetHeight at 1/1024 and 1/2048 of the way); a drop over 0x100 below the focus sets blockHold = 6, counts blockFrames and restores prevYaw (arg1), else counts clearFrames.
void Camera_ProbeGroundDrop_8004908C(CameraActor *arg0, s32 arg1) {
    SVECTOR sp10;
    Scratch8004908C *sc;
    s32 var_s0;
    s16 temp_s0;
    s16 temp_v0;

    sc = (Scratch8004908C *)0x1F800000;
    sp10.vx = sc->unk0 - arg0->eye.vx;
    sp10.vy = 0;
    sp10.vz = sc->unk4 - arg0->eye.vz;
    var_s0 = func_800303E0(func_80030200(&sp10, &sp10));
    if (var_s0 >= 0x41) {
        var_s0 = 0x40;
    }
    temp_s0 = Ground_GetHeight_80043420(arg0->eye.vx + ((sp10.vx * var_s0) >> 10), arg0->eye.vy,
                            arg0->eye.vz + ((sp10.vz * var_s0) >> 10));
    temp_v0 = Ground_GetHeight_80043420(arg0->eye.vx + ((sp10.vx * var_s0) >> 11), arg0->eye.vy,
                            arg0->eye.vz + ((sp10.vz * var_s0) >> 11));
    if (temp_s0 < sc->unk2 - 0x100 || temp_v0 < sc->unk2 - 0x100) {
        if (arg1 != 0 && arg0->swingTimer == 0) {
            arg0->yaw = arg0->prevYaw;
        }
        arg0->clearFrames = 0;
        if (arg0->blockFrames < 0xFF) {
            arg0->blockFrames++;
        }
        arg0->blockHold = 6;
    } else {
        if (arg0->blockHold == 0) {
            arg0->blockFrames = 0;
        }
        if (arg0->stillFrames == 0) {
            if (arg0->clearFrames < 0xFF) {
                arg0->clearFrames++;
            }
        }
    }
}
