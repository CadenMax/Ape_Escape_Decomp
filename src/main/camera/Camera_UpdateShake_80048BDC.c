#include "ctx.h"
#include "game.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u8  unk8;
} Struct800E6A10;

extern Struct800E6A10 D_800E6A10_camShake;

extern Game D_800EC410_game;

// Per frame (Camera_Update): counts the shake down and flips its offsets so the
// camera oscillates.
void Camera_UpdateShake_80048BDC(void) {
    if (D_800E6A10_camShake.unk8 != 0) {
        D_800E6A10_camShake.unk8--;
        D_800E6A10_camShake.unk0 = -D_800E6A10_camShake.unk0;
        D_800E6A10_camShake.unk2 = -D_800E6A10_camShake.unk2;
        D_800E6A10_camShake.unk4 = -D_800E6A10_camShake.unk4;
        if (D_800E6A10_camShake.unk8 < 4) {
            D_800E6A10_camShake.unk0 = D_800E6A10_camShake.unk0 / 2;
            D_800E6A10_camShake.unk2 = D_800E6A10_camShake.unk2 / 2;
            D_800E6A10_camShake.unk4 = D_800E6A10_camShake.unk4 / 2;
        }
        D_800EC410_game.cameraEye.vx += D_800E6A10_camShake.unk0;
        D_800EC410_game.cameraEye.vy += D_800E6A10_camShake.unk2;
        D_800EC410_game.cameraEye.vz += D_800E6A10_camShake.unk4;
        D_800EC410_game.cameraAt.vx += D_800E6A10_camShake.unk0 * 3 / 2;
        D_800EC410_game.cameraAt.vy += D_800E6A10_camShake.unk2 * 3 / 2;
        D_800EC410_game.cameraAt.vz += D_800E6A10_camShake.unk4 * 3 / 2;
    }
}
