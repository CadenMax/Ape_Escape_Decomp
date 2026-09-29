#include "ctx.h"

typedef struct MyActor {
    u8 pad0[0x24];
    u8 unk24[0x3C];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    u8 pad66[0x18];
    u8 unk7E;
    u8 pad7F[0x4C];
    s8 unkCB;
} MyActor;

typedef struct UVec {
    u16 vx;
    u16 vy;
    u16 vz;
    u16 pad;
} UVec;

typedef struct Unk800EC2A0 {
    u8 pad0[0x24];
    u16 unk24;
    u16 pad26;
    u16 unk28;
    u16 pad2A;
    u16 unk2C;
} Unk800EC2A0;

extern Unk800EC2A0 D_800EC2A0_player;

extern void func_8004B914(MyActor *, s32, UVec *);
extern void func_80047578(MyActor *, s32, s32, s32);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void func_800308B0(s32, MATRIX *);
extern void func_800300D0(MATRIX *, SVECTOR *, SVECTOR *);
extern void func_80047484(MyActor *, s32, s32, s32);

void func_8013D20C(MyActor *arg0) {
    UVec *sp = (UVec *)0x1F800000;
    UVec pos;
    SVECTOR vec;
    MATRIX mtx;
    s32 r;

    sp[2].vx = D_800EC2A0_player.unk24;
    sp[2].vy = D_800EC2A0_player.unk28;
    sp[2].vz = D_800EC2A0_player.unk2C;
    func_8004B914(arg0, 2, &pos);
    vec.vy = 0;
    vec.vx = sp[2].vz - pos.vz;
    vec.vz = pos.vx - sp[2].vx;
    func_80030200(&vec, &vec);
    Matrix_Identity_8004639C(&mtx);
    func_800308B0(0x5B, &mtx);
    func_800300D0(&mtx, &vec, &vec);
    r = 0x514;
    sp[1].vy = sp[2].vy + 0x100;
    sp[0].vy = sp[2].vy - 0x3E8;
    sp[1].vx = sp[2].vx + ((vec.vx * r) >> 12);
    sp[1].vz = sp[2].vz + ((vec.vz * r) >> 12);
    sp[0].vx = sp[2].vx - ((vec.vx * r) >> 12);
    sp[0].vz = sp[2].vz - ((vec.vz * r) >> 12);
    func_80047578(arg0, 2, 0x10, 2);
    func_80047484(arg0, 2, 0x10, 2);
}
