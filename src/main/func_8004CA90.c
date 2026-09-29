#include "ctx.h"

typedef struct {
    u8 pad0[3];
    u8 unk3;
    u8 pad4[6];
    SVECTOR pos;
    SVECTOR rot;
    u8 pad1A[0x33 - 0x1A];
    u8 unk33;
    u8 pad34[4];
    s32 r;
    u8 pad3C[4];
    s32 ang;
    u8 pad44[0x88 - 0x44];
    s16 timer;
    u8 pad8A[2];
    s16 unk8C;
    u8 pad8E[2];
    u8 mode;
    u8 unk91;
    u8 pad92[2];
    SVECTOR ofs;
    SVECTOR vel;
    u8 padA4[4];
    SVECTOR tgt;
} Actor;

typedef struct {
    u8 pad0[0x24];
    s32 x;
    s32 y;
    s32 z;
} Unk800EC2A0;

extern Unk800EC2A0 D_800EC2A0_player;
extern u8 D_800AF211;

extern void func_8004D8A0(Actor *, s32);
extern void func_8004B914(Actor *, s32, SVECTOR *);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void func_80030200(SVECTOR *, SVECTOR *);

void func_8004CA90(Actor *o) {
    SVECTOR a;
    SVECTOR b;
    s32 t;
    s16 h;

    o->unk33 = 0;
    if (o->timer == 0) {
        return;
    }
    if (o->timer > 0) {
        o->timer--;
    }
    if (o->unk3 != 0) {
        func_8004D8A0(o, o->unk3);
        return;
    }
    func_8004B914(o, o->unk91, &a);
    b = o->pos;
    switch (o->mode) {
    case 2:
        func_8004B914(o, o->unk91, &b);
        break;
    case 7:
        b.vx += o->vel.vx;
        b.vy += o->vel.vy;
        b.vz += o->vel.vz;
        break;
    case 5:
        b.vx = a.vx + ((func_8002FC40(o->ang) * o->r) >> 12);
        b.vz = a.vz + ((func_8002FB70(o->ang) * o->r) >> 12);
        t = o->unk8C + 0x1000;
        o->ang = (o->ang + t) % 0x1000;
        b.vy += o->vel.vy;
        o->r += o->vel.vx;
        break;
    case 8:
        h = b.vy + 0x80;
        a.vx = D_800EC2A0_player.x - b.vx;
        a.vy = D_800EC2A0_player.y - h;
        a.vz = D_800EC2A0_player.z - b.vz;
        func_80030200(&a, &a);
        b.vx = o->tgt.vx + (D_800EC2A0_player.x - o->tgt.vx) / 4;
        b.vz = o->tgt.vz + (D_800EC2A0_player.z - o->tgt.vz) / 4;
        a.vx = b.vx + (a.vx + o->ofs.vx) / 2;
        a.vy = b.vy + (a.vy + o->ofs.vy) / 2;
        a.vz = b.vz + (a.vz + o->ofs.vz) / 2;
        break;
    case 9:
        h = b.vy + 0x80;
        a.vx = D_800EC2A0_player.x - b.vx;
        a.vy = D_800EC2A0_player.y - h;
        a.vz = D_800EC2A0_player.z - b.vz;
        func_80030200(&a, &a);
        b = o->tgt;
        a.vx = b.vx + (a.vx + o->ofs.vx) / 2;
        a.vy = b.vy + (a.vy + o->ofs.vy) / 2;
        a.vz = b.vz + (a.vz + o->ofs.vz) / 2;
        o->unk33 = 1;
        break;
    }
    if (D_800AF211 != 0) {
        a.vy += 3;
        b.vy -= 6;
    }
    o->rot = a;
    o->pos = b;
}
