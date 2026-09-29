#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 pad1[0x1C - 1];
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
} Obj;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Pos;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 padC[0x20-0xC];
    s16 unk20;
    s16 pad22;
    s16 unk24;
    s16 unk26;
} Eff;

typedef struct {
    Eff *unk0;
    Obj *unk4;
    Pos *unk8;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    u8 unk12;
    u8 unk13;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    u8 pad1A[2];
} Fx;

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Cam;

typedef struct {
    s8 unk0[16504];
} DrawBuf;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    u8 pad10[0x70];
    union { DrawBuf unk80[2]; struct { u8 p[0x812E - 0x80]; u16 unk812E; } s; } u;
} Gfx;

typedef struct {
    s32 unk0[4];
} Model;

extern Gfx D_800EC410;
extern Cam D_800EC2A0_player;
extern Fx D_800BF3C0[];
extern u8 D_800B2A2C[];
extern Model D_800F4CF0[];
extern s32 D_800E7DC0[];
extern u16 D_800AE9D0;
extern MATRIX D_800E7980_viewMatrix;
extern DrawBuf D_800EC490[];

extern void Matrix_Identity_8004639C(MATRIX *);
extern void func_80030710(s32, MATRIX *);
extern void Effect_Spawn_80069918(s32, s16 *);
extern void func_80085700(s16 *, s16 *, s32);
extern void func_8014263C(s16 *, SVECTOR *);
extern void func_8014022C(s16 *, SVECTOR *);
extern s32 func_80043420(s32, s32, s32);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern Eff *func_80072280(void);
extern void Collision_Set_80071EA4(s32, Eff *, Cam *);
extern void func_8001486C(s16 *, MATRIX *);
extern void func_8002FF70(MATRIX *, MATRIX *, MATRIX *);
extern void func_800161E0(Model *, MATRIX *, s32 *);
extern void Model_Draw_80017CF4(DrawBuf *, s32 *, Model *);

void func_800857CC(void) {
    MATRIX m;
    MATRIX m2;
    SVECTOR v;
    Fx *e;
    s32 i;
    s32 y;
    s16 t;
    Eff *p;
    u16 k;

    Matrix_Identity_8004639C(&m2);
    func_80030710((D_800EC410.unk0 & 0xF) << 8, &m2);
    e = D_800BF3C0;
    for (i = 3; i >= 0; i--, e++) {
        if (e->unk12 == 0) {
            continue;
        }
        if ((u8)(e->unk4->unk0 - 1) < 2) {
            switch (e->unk12) {
            case 5:
                e->unk12 = 0;
                Effect_Spawn_80069918(0x10D, &e->unkC);
                v.vx = D_800EC2A0_player.unk24 - e->unkC;
                v.vy = 0;
                v.vz = D_800EC2A0_player.unk2C - e->unk10;
                do { k = D_800EC410.u.s.unk812E; } while (0);
                if (k == 0x42) {
                    func_8014263C(&e->unkC, &v);
                } else if (k == 0x38) {
                    func_8014022C(&e->unkC, &v);
                }
                break;
            case 2:
                Effect_Spawn_80069918(0x102, &e->unkC);
                e->unk18 = 0;
                e->unk16 = 0;
                e->unk14 = 0;
                func_80085700(&e->unkC, &e->unk14, 6);
                Effect_Spawn_80069918(0x113, &e->unkC);
                e->unk12 = 0;
                break;
            default:
                e->unk12 = 0;
                break;
            case 1:
                if (e->unk4->unk0 == 2) {
                    e->unk12 = 0;
                    break;
                }
                e->unk12 = 7;
                e->unk13 = 0;
                e->unk14 = -e->unk4->unk1C / 8;
                e->unk18 = -e->unk4->unk20 / 8;
                D_800AE9D0 = D_800AE9D0 * 5 + 1;
                e->unk16 = -((D_800AE9D0 >> 8) & 0x3F);
                break;
            }
            continue;
        }
        switch (e->unk12) {
        case 7:
            e->unkC += e->unk14;
            e->unkE += e->unk16;
            e->unk10 += e->unk18;
            e->unk13++;
            e->unk16 += 0xC;
            y = func_80043420(e->unkC, e->unkE, e->unk10) - 0x20;
            if (e->unkE >= (s16)y) {
                e->unkE = y;
                e->unk14 /= 2;
                t = -e->unk16 / 3;
                e->unk16 = t;
                e->unk18 /= 2;
                if (t >= -0x13) {
                    e->unk12 = 0;
                } else {
                    Effect_Spawn_80069918(4, &e->unkC);
                }
            }
            if (e->unk13 >= 0x3C) {
                e->unk12 = 0;
            }
            break;
        case 5:
            Effect_Spawn_80069918(4, &e->unkC);
            e->unk4->unk1E += 4;
            break;
        case 3:
            if (e->unk8 != 0) {
                e->unk4->unk1C = e->unk4->unk1C * 925 >> 10;
                e->unk4->unk1E = e->unk4->unk1E * 925 >> 10;
                e->unk4->unk20 = e->unk4->unk20 * 925 >> 10;
                v.vx = e->unk8->x - e->unkC;
                v.vy = e->unk8->y - (s16)(e->unkE + 0x40);
                v.vz = e->unk8->z - e->unk10;
                func_80030200(&v, &v);
                e->unk4->unk1C += v.vx >> 8;
                e->unk4->unk1E += v.vy >> 8;
                e->unk4->unk20 += v.vz >> 8;
                e->unk4->unk1C = e->unk4->unk1C < -0x60 ? -0x60 : (e->unk4->unk1C > 0x60 ? 0x60 : e->unk4->unk1C);
                e->unk4->unk1E = e->unk4->unk1E < -0x60 ? -0x60 : (e->unk4->unk1E > 0x60 ? 0x60 : e->unk4->unk1E);
                e->unk4->unk20 = e->unk4->unk20 < -0x60 ? -0x60 : (e->unk4->unk20 > 0x60 ? 0x60 : e->unk4->unk20);
            }
            break;
        case 6:
            if (++e->unk13 >= 10) {
                e->unk12 = 0;
                break;
            }
            e->unk0 = p = func_80072280();
            if (p != 0) {
                p->unk0 = e->unkC;
                e->unk0->unk4 = e->unkE;
                e->unk0->unk8 = e->unk10;
                e->unk0->unk20 = e->unk13 * 48;
                e->unk0->unk24 = 0xE36;
                e->unk0->unk26 = 0x203;
                Collision_Set_80071EA4(0x11, e->unk0, &D_800EC2A0_player);
            }
            break;
        }
        if (e->unk12 != 6) {
            func_8001486C(&e->unk4->unk1C, &m);
            m.t[0] = e->unkC;
            m.t[1] = e->unkE;
            m.t[2] = e->unk10;
            func_8002FF70(&m, &m2, &m);
            func_8002FF70(&D_800E7980_viewMatrix, &m, &m);
            { Model *mp; s32 k; k = D_800B2A2C[e->unk12]; mp = D_800F4CF0; func_800161E0(&mp[k], &m, D_800E7DC0); }
            { Model_Draw_80017CF4(&D_800EC410.u.unk80[D_800EC410.unkC], D_800E7DC0, &D_800F4CF0[D_800B2A2C[e->unk12]]); }
        }
    }
}
