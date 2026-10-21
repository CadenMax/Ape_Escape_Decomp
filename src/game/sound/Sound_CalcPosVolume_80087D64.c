#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern SVECTOR D_800BF748_soundListener;
extern s32 SquareRoot0(s32);
extern void VectorNormalSS(SVECTOR *, SVECTOR *);

s32 Sound_CalcPosVolume_80087D64(SVECTOR *pos, s16 range, s16 *out) {
    SVECTOR v;
    SVECTOR srcDir;
    SVECTOR eye;
    SVECTOR viewDir;
    s32 dist;
    s32 left;
    s32 right;
    s32 c;
    s32 dx, dy, dz;

    out[1] = 0;
    out[0] = 0;
    dx = D_800BF748_soundListener.vx - pos->vx;
    dy = D_800BF748_soundListener.vy - pos->vy;
    dz = D_800BF748_soundListener.vz - pos->vz;
    dist = SquareRoot0(dx * dx + dy * dy + dz * dz);
    if (range < dist) {
        return 0;
    }

    if (dist <= 0x800) {
        left = 0x1000;
        right = left;
    } else {
        left = ((range - dist) << 12) / (range - 0x800);
        right = left;
    }

    if (D_800EC410_game.stereo != 0) {
        eye = D_800EC410_game.cameraEye;
        v.vx = pos->vx - eye.vx;
        v.vy = 0;
        v.vz = pos->vz - eye.vz;
        VectorNormalSS(&v, &srcDir);
        v.vy = 0;
        v.vx = D_800EC410_game.cameraAt.vx - eye.vx;
        v.vz = D_800EC410_game.cameraAt.vz - eye.vz;
        VectorNormalSS(&v, &viewDir);
        c = -viewDir.vz * srcDir.vx + viewDir.vx * srcDir.vz;
        if (c > 0) {
            c >>= 12;
            right = right * (0x1000 - c) / 4096;
        } else {
            c = -c;
            c /= 4096;
            left = left * (0x1000 - c) / 4096;
        }
    }

    out[1] = right;
    out[0] = left;

    if (right < 8 && left < 8) {
        return 0;
    }

    return 1;
}
