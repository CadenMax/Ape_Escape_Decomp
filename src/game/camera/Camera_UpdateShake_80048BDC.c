#include "ctx.h"
#include "game.h"

typedef struct {
    s16 ofsX;                           // shake offset x: added to cameraEye.vx and *3/2 to cameraAt.vx, negated each frame
    s16 ofsY;                           // shake offset y: added to cameraEye.vy and *3/2 to cameraAt.vy, negated each frame
    s16 ofsZ;                           // shake offset z: added to cameraEye.vz and *3/2 to cameraAt.vz, negated each frame
    s16 unk6;
    u8  timer;                          // frames of shake left (10 / 11 / 12 by level); offsets halve below 4
} Struct800E6A10;

extern Struct800E6A10 D_800E6A10_camShake;

extern Game D_800EC410_game;

// Per frame (Camera_Update): counts the shake down and flips its offsets so the
// camera oscillates.
void Camera_UpdateShake_80048BDC(void) {
    if (D_800E6A10_camShake.timer != 0) {
        D_800E6A10_camShake.timer--;
        D_800E6A10_camShake.ofsX = -D_800E6A10_camShake.ofsX;
        D_800E6A10_camShake.ofsY = -D_800E6A10_camShake.ofsY;
        D_800E6A10_camShake.ofsZ = -D_800E6A10_camShake.ofsZ;

        if (D_800E6A10_camShake.timer < 4) {
            D_800E6A10_camShake.ofsX = D_800E6A10_camShake.ofsX / 2;
            D_800E6A10_camShake.ofsY = D_800E6A10_camShake.ofsY / 2;
            D_800E6A10_camShake.ofsZ = D_800E6A10_camShake.ofsZ / 2;
        }

        D_800EC410_game.cameraEye.vx += D_800E6A10_camShake.ofsX;
        D_800EC410_game.cameraEye.vy += D_800E6A10_camShake.ofsY;
        D_800EC410_game.cameraEye.vz += D_800E6A10_camShake.ofsZ;
        D_800EC410_game.cameraAt.vx += D_800E6A10_camShake.ofsX * 3 / 2;
        D_800EC410_game.cameraAt.vy += D_800E6A10_camShake.ofsY * 3 / 2;
        D_800EC410_game.cameraAt.vz += D_800E6A10_camShake.ofsZ * 3 / 2;
    }
}
