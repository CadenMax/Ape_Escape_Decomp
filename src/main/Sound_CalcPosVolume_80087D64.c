#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern SVECTOR D_800BF748_soundListener;
extern s32 func_800303E0(s32);
extern void func_80030200(SVECTOR *, SVECTOR *);

s32 Sound_CalcPosVolume_80087D64(SVECTOR *pos, s16 range, s16 *out) {
    SVECTOR sp10;
    SVECTOR sp18;
    SVECTOR sp20;
    SVECTOR sp28;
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
    dist = func_800303E0(dx * dx + dy * dy + dz * dz);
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
        sp20 = D_800EC410_game.cameraEye;
        sp10.vx = pos->vx - sp20.vx;
        sp10.vy = 0;
        sp10.vz = pos->vz - sp20.vz;
        func_80030200(&sp10, &sp18);
        sp10.vy = 0;
        sp10.vx = D_800EC410_game.cameraAt.vx - sp20.vx;
        sp10.vz = D_800EC410_game.cameraAt.vz - sp20.vz;
        func_80030200(&sp10, &sp28);
        c = -sp28.vz * sp18.vx + sp28.vx * sp18.vz;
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
