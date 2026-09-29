#include "ctx.h"

typedef struct Obj {
    u8 pad0[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad30[0xAC - 0x30];
    s16 unkAC;
    u8 padAE[0xB2 - 0xAE];
    s16 unkB2;
    u8 padB4[0xCB - 0xB4];
    s8 unkCB;
} Obj;

typedef struct Bullet {
    s16 x;
    s16 y;
    s16 z;
    s16 vx;
    s16 vy;
    s16 vz;
    u16 unkC;
    s16 unkE;
    s16 unk10;
    u8 pad12[2];
} Bullet;

typedef struct Player {
    u8 pad0[0x24];
    s32 x;
    s32 y;
    s32 z;
} Player;

extern Bullet D_80144640[];
extern Player D_800EC2A0_player;

extern s32 func_8013F5F4(void);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern s32 func_80046638(s32, s32, s32);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern void Obj_PlaySE_80055424(Obj *, s32);

void func_8013F630(Obj *o, s16 ox, s16 oy, s16 oz, s32 mode) {
    SVECTOR v;
    Bullet *b;
    s32 idx;
    s32 ang;
    s16 cs, sn;
    s32 d;
    s32 t;
    s32 dy;
    s32 p1, p2, p3, p4;

    idx = func_8013F5F4();
    if (idx == -1) {
        return;
    }
    b = &D_80144640[idx];
    { s32 _k = 0x1000; ang = (o->unkAC + (o->unkB2 + _k)) % 0x1000; }
    cs = func_8002FC40(ang);
    sn = func_8002FB70(ang);
    p1 = cs * oz >> 12;
    p2 = sn * ox >> 12;
    b->x = p2 + (o->x + p1);
    b->y = o->y - oy;
    p3 = sn * oz >> 12;
    p4 = -(cs * ox) >> 12;
    b->z = p4 + (o->z + p3);
    b->unkC++;
    d = func_80046638(D_800EC2A0_player.x - b->x, 0, D_800EC2A0_player.z - b->z);
    if (mode != 0) {
        if (d > 0x400) {
            v.vx = D_800EC2A0_player.x - b->x;
            v.vy = 0;
            v.vz = D_800EC2A0_player.z - b->z;
            func_80030200(&v, &v);
            b->vx = v.vx / 72;
            b->vz = v.vz / 72;
            b->unk10 = 1;
            t = d / 56;
            if (t == 0) {
                b->vy = 0;
            } else {
                { s32 _k = 0x80; b->vy = (D_800EC2A0_player.y - (b->y + _k)) / t - t / 2; }
            }
        } else {
            v.vx = D_800EC2A0_player.x - b->x;
            { s32 _k = 0x80; v.vy = D_800EC2A0_player.y - (b->y + _k); }
            v.vz = D_800EC2A0_player.z - b->z;
            func_80030200(&v, &v);
            b->vx = v.vx / 72;
            b->vy = v.vy / 72;
            b->vz = v.vz / 72;
            b->unk10 = 0;
        }
    } else {
        t = d / 85;
        b->unk10 = 2;
        b->vx = cs / 48;
        b->vz = sn / 48;
        if (t == 0) {
            b->vy = 0;
        } else {
            { s32 _k = 0x80; dy = D_800EC2A0_player.y - (b->y + _k); }
            if (dy < -0x64) {
                dy = -0x64;
            }
            b->vy = dy / t - t;
        }
    }
    b->unkE = o->unkCB;
    Obj_PlaySE_80055424(o, 0x77);
}
