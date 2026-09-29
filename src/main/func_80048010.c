#include "ctx.h"

typedef struct {
    u8 pad0[0xA];
    SVECTOR a;
    SVECTOR b;
} Thing;

typedef struct {
    u8 pad0[8];
    Thing *thing;
    u8 padC[0x1C - 0xC];
    SVECTOR eye;
    SVECTOR at;
    u8 pad2C[2];
    u8 mode;
    u8 pad2F;
    u16 t;
} Unk800E6990;

typedef struct {
    u8 pad0[0x8260];
    SVECTOR eye;
    SVECTOR at;
} UnkEC410;

extern Unk800E6990 D_800E6990_cameraCtl;
extern UnkEC410 D_800EC410;

void func_80048010(void) {
    Thing *th;
    SVECTOR a;
    SVECTOR b;
    s32 t;
    s32 inv;

    th = D_800E6990_cameraCtl.thing;
    if (D_800E6990_cameraCtl.t == 0) {
        D_800EC410.eye = th->a;
        D_800EC410.at = th->b;
        return;
    }
    switch (D_800E6990_cameraCtl.mode) {
    case 0:
    default:
        if (D_800E6990_cameraCtl.t < 0x20) {
            D_800E6990_cameraCtl.t -= 1;
        } else {
            D_800E6990_cameraCtl.t -= 3;
        }
        break;
    case 1:
        if (D_800E6990_cameraCtl.t < 0x30) {
            D_800E6990_cameraCtl.t = D_800E6990_cameraCtl.t * 7 / 8;
        } else {
            D_800E6990_cameraCtl.t -= 8;
        }
        break;
    case 2:
        D_800E6990_cameraCtl.t = D_800E6990_cameraCtl.t * 3 / 4;
        break;
    case 3:
        D_800E6990_cameraCtl.t = 0;
        break;
    }
    a = th->a;
    b = th->b;
    t = D_800E6990_cameraCtl.t;
    inv = 0x80 - t;
    D_800EC410.eye.vx = (D_800E6990_cameraCtl.eye.vx * t + a.vx * inv) / 128;
    D_800EC410.eye.vy = (D_800E6990_cameraCtl.eye.vy * t + a.vy * inv) / 128;
    D_800EC410.eye.vz = (D_800E6990_cameraCtl.eye.vz * t + a.vz * inv) / 128;
    D_800EC410.at.vx = (D_800E6990_cameraCtl.at.vx * t + b.vx * inv) / 128;
    D_800EC410.at.vy = (D_800E6990_cameraCtl.at.vy * t + b.vy * inv) / 128;
    D_800EC410.at.vz = (D_800E6990_cameraCtl.at.vz * t + b.vz * inv) / 128;
}
