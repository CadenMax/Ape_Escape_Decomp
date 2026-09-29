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

void func_8013D000(MyActor *arg0) {
    UVec *sp = (UVec *)0x1F800000;
    UVec pos;
    SVECTOR vec;
    MATRIX mtx;

    sp[2].vx = D_800EC2A0_player.unk24;
    sp[2].vy = D_800EC2A0_player.unk28;
    sp[2].vz = D_800EC2A0_player.unk2C;
    func_8004B914(arg0, 2, &pos);
    sp[1].vx = sp[2].vx;
    sp[1].vy = sp[2].vy - 0x190;
    sp[1].vz = sp[2].vz;
    func_80047578(arg0, 0x10, 8, 0x10);
    vec.vy = 0;
    vec.vx = pos.vx - sp[2].vx;
    vec.vz = pos.vz - sp[2].vz;
    func_80030200(&vec, &vec);
    Matrix_Identity_8004639C(&mtx);
    func_800308B0(0x111, &mtx);
    func_800300D0(&mtx, &vec, &vec);
    sp[0].vx = pos.vx - ((vec.vx * 0x39D) >> 11);
    sp[0].vz = pos.vz - ((vec.vz * 0x39D) >> 11);
    sp[0].vy = sp[2].vy - 0x400;
    func_80047484(arg0, 0x10, 0x10, 0x10);
}
