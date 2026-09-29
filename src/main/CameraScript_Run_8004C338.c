#include "ctx.h"

typedef struct {
    u8 pad0[2];
    u8 unk2;
    u8 unk3;
    u8 pad4[6];
    s16 unkA;
    s16 unkC;
    s16 unkE;
    u8 pad10[2];
    SVECTOR unk12;
    u8 pad1A[0x38 - 0x1A];
    s32 unk38;
    u8 pad3C[4];
    s32 unk40;
    u8 pad44[0x84 - 0x44];
    s16 *unk84;
    s16 unk88;
    s16 unk8A;
    s16 unk8C;
    u8 pad8E[2];
    u8 unk90;
    u8 unk91;
    u8 unk92;
    u8 pad93;
    SVECTOR unk94;
    s16 unk9C;
    s16 unk9E;
    s16 unkA0;
    u8 padA2[2];
    s16 unkA4;
    s16 unkA6;
    SVECTOR unkA8;
} Actor;

typedef struct {
    u8 pad0[0x34];
    s16 unk34;
    s16 unk36;
    u8 pad38[0x3F - 0x38];
    u8 unk3F;
    u8 unk40;
} Unk6990;

typedef struct {
    u8 pad0[0x260];
    s16 unk260;
    s16 pad262;
    s16 unk264;
} Unk4410;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3;

extern Unk6990 D_800E6990_cameraCtl;
extern Unk4410 D_800F4410;
extern Vec3 D_800F4670_cameraEye;
extern char D_800A4DE4[];

extern void func_800A3800(char *, s32);
extern void func_8004BA2C(s32);
extern void func_8004B914(Actor *, s32, SVECTOR *);
extern void func_8004B8A0(Actor *, s32, SVECTOR *);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern s32 Math_AngleXZ_80046360(s32, s32);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void func_800472B0(s32);
extern s32 func_80049534(void);

// Camera-script interpreter: an unknown opcode prints "camera script error!!
// ..(%d)" (D_800A4DE4). Runs 16-bit opcodes from o->unk84 (o->unk88 nonzero
// pauses it). Opcode 22 <n> calls func_8004BA2C(n), whose case 2 leaves the
// stage (exit reason 0x13, then 0x14 and 8 -> results), so reaching a stage's
// exit/goal runs through a camera script.
void CameraScript_Run_8004C338(Actor *o) {
    SVECTOR p10;
    SVECTOR d;
    SVECTOR p20;
    SVECTOR p28;
    SVECTOR p30;
    SVECTOR p38;
    s16 *pc;
    s16 *scr;
    s32 done;
    s16 op;
    s32 n;
    s32 a;
    s32 r;
    s16 v1, v2, v3, v4, v5, v6, v7, v8, v9;
    s32 n2;
    s32 k;

    done = 0;
    scr = (s16 *)0x1F800000;
    if (o->unk84 == 0 || o->unk88 != 0) {
        return;
    }
    pc = o->unk84;
    do {
        op = *(u16 *)pc;
        pc++;
        k = op;
        switch (k) {
        default:
            func_800A3800(D_800A4DE4, k);
            done = 1;
            break;
        case 1:
            done = 1;
            pc = (s16 *)((u8 *)pc + *pc);
            break;
        case 10:
            o->unk91 = 0;
            o->unkA6 = 0;
            o->unkA4 = 0;
            break;
        case 11:
            o->unk91 = 1;
            o->unkA6 = 0;
            o->unkA4 = 0;
            break;
        case 12:
            o->unk91 = 2;
            o->unkA6 = 0;
            o->unkA4 = 0;
            break;
        case 13:
            o->unkA4 = *pc++;
            o->unkA6 = *pc++;
            break;
        case 14:
            o->unk92 = 0;
            break;
        case 15:
            o->unk92 = 1;
            break;
        case 22:
            a = *pc++;
            o->unk84 = pc;
            func_8004BA2C(a);
            pc = o->unk84;
            break;
        case 3:
            v1 = *pc++;
            D_800E6990_cameraCtl.unk3F = 1;
            D_800E6990_cameraCtl.unk34 = v1;
            break;
        case 4:
            v2 = *pc++;
            D_800E6990_cameraCtl.unk40 = 1;
            D_800E6990_cameraCtl.unk36 = v2;
            break;
        case 21:
            scr[0] += *pc++;
            scr[1] += *pc++;
            scr[2] += *pc++;
            break;
        case 26:
            a = *pc;
            func_8004B914(o, o->unk91, &p10);
            d.vy = 0;
            d.vx = D_800F4410.unk260 - p10.vx;
            d.vz = D_800F4410.unk264 - p10.vz;
            func_80030200(&d, &d);
            r = Math_AngleXZ_80046360(d.vx, d.vz);
            pc++;
            if (o->unk91 == 0) {
                o->unk40 = r;
                o->unk38 = a;
            }
            o->unkA = p10.vx + (d.vx * a >> 12);
            o->unkC = p10.vy + *pc;
            o->unkE = p10.vz + (d.vz * a >> 12);
            o->unk12 = p10;
            pc++;
            break;
        case 16:
            a = (*pc++ << 12) / 360;
            n = *pc;
            func_8004B914(o, *(volatile u8 *)&o->unk91, &p20);
            func_8004B8A0(o, o->unk91, &p28);
            pc++;
            r = Math_AngleXZ_80046360(p28.vx, p28.vz);
            n2 = a + 0x1000;
            a = (r + n2) % 4096;
            if (o->unk91 == 0) {
                o->unk40 = a;
                o->unk38 = n;
            }
            o->unkA = p20.vx + (func_8002FC40(a) * n >> 12);
            o->unkC = p20.vy + *pc;
            o->unkE = p20.vz + (func_8002FB70(a) * n >> 12);
            o->unk12 = p20;
            pc++;
            break;
        case 17:
            a = (*pc++ << 12) / 360;
            n = *pc;
            func_8004B914(o, *(volatile u8 *)&o->unk91, &p30);
            pc++;
            if (o->unk91 == 0) {
                o->unk38 = n;
            }
            o->unk40 = a;
            o->unkA = p30.vx + (func_8002FC40(a) * n >> 12);
            o->unkC = p30.vy + *pc;
            pc++;
            o->unkE = p30.vz + (func_8002FB70(a) * n >> 12);
            func_8004B914(o, o->unk91, &o->unk12);
            break;
        case 5:
            func_8004B914(o, o->unk91, (SVECTOR *)scr);
            break;
        case 2:
            done = 1;
            func_800472B0(o->unk2);
            break;
        case 19:
            v3 = *pc++;
            o->unk90 = 5;
            o->unk8A = v3;
            o->unk88 = v3;
            done = 1;
            o->unk8C = (*pc++ << 12) / 360;
            o->unk9C = *pc++;
            o->unk9E = *pc++;
            break;
        case 18:
            v4 = *pc;
            o->unk90 = 7;
            o->unk8A = v4;
            o->unk88 = v4;
            func_8004B914(o, o->unk91, &p38);
            pc++;
            p38.vx -= o->unkA;
            p38.vy -= o->unkC;
            p38.vz -= o->unkE;
            func_80030200(&p38, &p38);
            o->unk94 = p38;
            a = *pc;
            o->unk9C = p38.vx * a >> 12;
            o->unk9E = p38.vy * a >> 12;
            done = 1;
            pc++;
            o->unkA0 = p38.vz * a >> 12;
            break;
        case 23:
            v5 = *pc++;
            done = 1;
            o->unk8A = v5;
            o->unk88 = v5;
            o->unk3 = *(u8 *)pc;
            pc++;
            break;
        case 6:
            o->unk90 = 2;
            v6 = *pc++;
            done = 1;
            o->unk8A = v6;
            o->unk88 = v6;
            break;
        case 7:
        case 8:
            v7 = *pc++;
            done = 1;
            o->unk90 = 3;
            o->unk8A = v7;
            o->unk88 = v7;
            break;
        case 9:
            v8 = *pc++;
            o->unk90 = 1;
            done = 1;
            o->unk8A = v8;
            o->unk88 = v8;
            break;
        case 20:
        case 25:
            v9 = *pc;
            o->unk90 = 8;
            o->unk8A = v9;
            o->unk88 = v9;
            pc++;
            if (op != 20) {
                o->unk90 = 9;
            }
            o->unkA = *pc++;
            done = 1;
            o->unkC = *pc++;
            o->unkE = *pc++;
            o->unk94.vx = *pc++;
            o->unk94.vy = *pc++;
            o->unk94.vz = *pc;
            o->unkA8 = *(SVECTOR *)&o->unkA;
            pc++;
            break;
        case 24:
            D_800F4670_cameraEye.x = *pc++;
            D_800F4670_cameraEye.y = *pc++;
            D_800F4670_cameraEye.z = *pc++;
            func_80049534();
            break;
        }
    } while (done == 0);
    o->unk84 = pc;
}
