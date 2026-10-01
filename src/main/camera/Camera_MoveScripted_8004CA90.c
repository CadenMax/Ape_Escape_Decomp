#include "ctx.h"
#include "player.h"
#include "camera.h"

extern Player D_800EC2A0_player;
extern u8 D_800AF211_scriptLookDown;

extern void Camera_CallMotionHook_8004D8A0(CameraActor *, s32);
extern void Camera_GetAimPoint_8004B914(CameraActor *, s32, SVECTOR *);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void func_80030200(SVECTOR *, SVECTOR *);

void Camera_MoveScripted_8004CA90(CameraActor *o) {
    SVECTOR a;
    SVECTOR b;
    s32 t;
    s16 h;

    o->snap = 0;
    if (o->timer == 0) {
        return;
    }
    if (o->timer > 0) {
        o->timer--;
    }
    if (o->motionHook != 0) {
        Camera_CallMotionHook_8004D8A0(o, o->motionHook);
        return;
    }
    Camera_GetAimPoint_8004B914(o, o->aim, &a);
    b = o->eye;
    switch (o->mode) {
    case 2:
        Camera_GetAimPoint_8004B914(o, o->aim, &b);
        break;
    case 7:
        b.vx += o->vel.vx;
        b.vy += o->vel.vy;
        b.vz += o->vel.vz;
        break;
    case 5:
        b.vx = a.vx + ((func_8002FC40(o->yaw) * o->dist) >> 12);
        b.vz = a.vz + ((func_8002FB70(o->yaw) * o->dist) >> 12);
        t = o->orbitSpeed + 0x1000;
        o->yaw = (o->yaw + t) % 0x1000;
        b.vy += o->vel.vy;
        o->dist += o->vel.vx;
        break;
    case 8:
        h = b.vy + 0x80;
        a.vx = D_800EC2A0_player.posX - b.vx;
        a.vy = D_800EC2A0_player.posY - h;
        a.vz = D_800EC2A0_player.posZ - b.vz;
        func_80030200(&a, &a);
        b.vx = o->anchor.vx + (D_800EC2A0_player.posX - o->anchor.vx) / 4;
        b.vz = o->anchor.vz + (D_800EC2A0_player.posZ - o->anchor.vz) / 4;
        a.vx = b.vx + (a.vx + o->ofs.vx) / 2;
        a.vy = b.vy + (a.vy + o->ofs.vy) / 2;
        a.vz = b.vz + (a.vz + o->ofs.vz) / 2;
        break;
    case 9:
        h = b.vy + 0x80;
        a.vx = D_800EC2A0_player.posX - b.vx;
        a.vy = D_800EC2A0_player.posY - h;
        a.vz = D_800EC2A0_player.posZ - b.vz;
        func_80030200(&a, &a);
        b = o->anchor;
        a.vx = b.vx + (a.vx + o->ofs.vx) / 2;
        a.vy = b.vy + (a.vy + o->ofs.vy) / 2;
        a.vz = b.vz + (a.vz + o->ofs.vz) / 2;
        o->snap = 1;
        break;
    }
    if (D_800AF211_scriptLookDown != 0) {
        a.vy += 3;
        b.vy -= 6;
    }
    o->at = a;
    o->eye = b;
}
