#include "ctx.h"

typedef struct Unk6A10 {
    s16 ofsX;                           // shake offset x: added to cameraEye.vx and *3/2 to cameraAt.vx, negated each frame
    s16 ofsY;                           // shake offset y: added to cameraEye.vy and *3/2 to cameraAt.vy, negated each frame
    s16 ofsZ;                           // shake offset z: added to cameraEye.vz and *3/2 to cameraAt.vz, negated each frame
    s16 unk6;
    u8 timer;                           // frames of shake left (10 / 11 / 12 by level); offsets halve below 4
    u8 level;                           // strength of the running shake (Camera_Shake arg, 0..2)
} Unk6A10;

extern Unk6A10 D_800E6A10_camShake;
extern u16 D_800AE9D0_rand1;

// Starts a camera shake of strength `level` (0..2; a weaker one does not override
// a stronger one still running): random offsets in D_800E6A10_camShake for 10 /
// 11 / 12 frames. 54 calling functions (94 call sites), main and the overlays.
void Camera_Shake_80048A20(s32 level) {
    u32 rnd;

    if ((D_800E6A10_camShake.timer == 0) || (level >= (s32)D_800E6A10_camShake.level)) {
        D_800E6A10_camShake.level = level;
        switch (level) {
        case 0:
        default:
            D_800E6A10_camShake.timer = 0xA;
            rnd = D_800AE9D0_rand1 * 5 + 1;
            D_800AE9D0_rand1 = rnd;
            D_800E6A10_camShake.ofsX = ((rnd >> 8) & 3) - 2;
            rnd = D_800AE9D0_rand1 * 5 + 1;
            D_800AE9D0_rand1 = rnd;
            D_800E6A10_camShake.ofsY = ((rnd >> 8) & 8) - 4;
            rnd = D_800AE9D0_rand1 * 5 + 1;
            D_800AE9D0_rand1 = rnd;
            D_800E6A10_camShake.ofsZ = ((rnd >> 8) & 3) - 2;
            break;
        case 1:
            D_800E6A10_camShake.timer = 0xB;
            rnd = D_800AE9D0_rand1 * 5 + 1;
            D_800AE9D0_rand1 = rnd;
            D_800E6A10_camShake.ofsX = ((rnd >> 8) & 7) - 4;
            rnd = D_800AE9D0_rand1 * 5 + 1;
            D_800AE9D0_rand1 = rnd;
            D_800E6A10_camShake.ofsY = ((rnd >> 8) & 0x10) - 8;
            rnd = D_800AE9D0_rand1 * 5 + 1;
            D_800AE9D0_rand1 = rnd;
            D_800E6A10_camShake.ofsZ = ((rnd >> 8) & 7) - 4;
            break;
        case 2:
            D_800E6A10_camShake.timer = 0xC;
            rnd = D_800AE9D0_rand1 * 5 + 1;
            D_800AE9D0_rand1 = rnd;
            D_800E6A10_camShake.ofsX = ((rnd >> 8) & 0xF) - 8;
            rnd = D_800AE9D0_rand1 * 5 + 1;
            D_800AE9D0_rand1 = rnd;
            D_800E6A10_camShake.ofsY = ((rnd >> 8) & 0x20) - 0x10;
            rnd = D_800AE9D0_rand1 * 5 + 1;
            D_800AE9D0_rand1 = rnd;
            D_800E6A10_camShake.ofsZ = ((rnd >> 8) & 0xF) - 8;
            break;
        }
    }
}
