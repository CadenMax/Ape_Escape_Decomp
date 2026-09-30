#include "ctx.h"

typedef struct Unk6A10 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u8 unk8;
    u8 unk9;
} Unk6A10;

extern Unk6A10 D_800E6A10_camShake;
extern u16 D_800AE9D0_rand1;

// Starts a camera shake of strength `level` (0..2; a weaker one does not override
// a stronger one still running): random offsets in D_800E6A10_camShake for 10 /
// 11 / 12 frames. 54 callers.
void Camera_Shake_80048A20(s32 level) {
    u32 rnd;

    if ((D_800E6A10_camShake.unk8 == 0) || (level >= (s32)D_800E6A10_camShake.unk9)) {
        D_800E6A10_camShake.unk9 = level;
        if (level == 1) {
            goto lab1;
        }
        if (level > 1) {
            if (level == 2) {
                goto lab2;
            }
        }
        D_800E6A10_camShake.unk8 = 0xA;
        rnd = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D0_rand1 = rnd;
        D_800E6A10_camShake.unk0 = ((rnd >> 8) & 3) - 2;
        rnd = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D0_rand1 = rnd;
        D_800E6A10_camShake.unk2 = ((rnd >> 8) & 8) - 4;
        rnd = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D0_rand1 = rnd;
        D_800E6A10_camShake.unk4 = ((rnd >> 8) & 3) - 2;
        return;
    lab1:
        D_800E6A10_camShake.unk8 = 0xB;
        rnd = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D0_rand1 = rnd;
        D_800E6A10_camShake.unk0 = ((rnd >> 8) & 7) - 4;
        rnd = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D0_rand1 = rnd;
        D_800E6A10_camShake.unk2 = ((rnd >> 8) & 0x10) - 8;
        rnd = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D0_rand1 = rnd;
        D_800E6A10_camShake.unk4 = ((rnd >> 8) & 7) - 4;
        return;
    lab2:
        D_800E6A10_camShake.unk8 = 0xC;
        rnd = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D0_rand1 = rnd;
        D_800E6A10_camShake.unk0 = ((rnd >> 8) & 0xF) - 8;
        rnd = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D0_rand1 = rnd;
        D_800E6A10_camShake.unk2 = ((rnd >> 8) & 0x20) - 0x10;
        rnd = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D0_rand1 = rnd;
        D_800E6A10_camShake.unk4 = ((rnd >> 8) & 0xF) - 8;
    }
}
