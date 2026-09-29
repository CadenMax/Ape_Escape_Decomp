#include "ctx.h"
#define ABS(x) ((x) >= 0 ? (x) : -(x))

typedef struct Anim {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s8 pad6[0x16 - 6];
    s16 unk16;
} Anim;

typedef struct EntryA {
    s8 pad0[0x18];
    u16 unk18;
    s8 pad1A[0x38 - 0x1A];
} EntryA;

typedef struct Glob {
    u8 unk0;
    s8 pad1[0x8214 - 1];
    EntryA *unk8214;
} Glob;

typedef struct Cam {
    u8 pad0[0x24];
    s32 x;
    s32 y;
    s32 z;
} Cam;

typedef struct Eff {
    VECTOR pos;
    u8 pad10[8];
    SVECTOR rot;
    s16 unk20;
    u8 pad22[2];
    s16 unk24;
    s16 unk26;
} Eff;

extern Glob D_800EC410;
extern Cam D_800EC2A0_player;
extern s32 D_800EC2C4;
extern s32 D_800EC2C8;
extern s32 D_800EC2CC;
extern s16 D_800AFB02;
extern u16 D_800AE9D0;

extern void Sound_StopSE_80088144(s32, s32);
extern void func_8006F2D4(SVECTOR *, SVECTOR *, s32);
extern void func_80087C0C(s32, s32, s32, SVECTOR *);
extern Eff *func_80072280(void);
extern void Collision_Set_80071EA4(s32, Eff *, s32);

s32 func_80142508(Anim *arg0) {
    SVECTOR p0;
    SVECTOR p1;
    SVECTOR rot;
    VECTOR pos;
    Eff *e;
    s32 i;
    s32 j;
    s32 d;
    s32 c;
    SVECTOR *pp;
    u16 t;

    if (arg0->unk2 == 0) {
        if (D_800AFB02 == 1) {
            EntryA *e;
            arg0->unk2 = 1;
            e = &D_800EC410.unk8214[arg0->unk4];
            e->unk18 |= 0x8000;
            Sound_StopSE_80088144(0x66, arg0->unk16);
        } else {
            for (i = 0; i < 8; i++) {
                p1.vx = -0x1400;
                d = ((i + 1) << 10) / 9;
                pp = &p1;
                p0.vx = -0x1400;
                p0.vz = -0x1A00;
                p1.vz = -0x1E00;
                p0.vy = p1.vy = -0x1800 - d;
                c = D_800EC410.unk0;
                t = D_800AE9D0 * 5 + 1;
                D_800AE9D0 = t;
                func_8006F2D4(&p0, pp, c * (t >> 8));
                D_800AE9D0 = D_800AE9D0 * 5 + 1;
                func_8006F2D4(&p0, pp, D_800EC410.unk0 * (D_800AE9D0 >> 8));
            }
            rot.vx = -0x1400;
            rot.vy = -0x1A00;
            rot.vz = -0x1C00;
            func_80087C0C(0x66, arg0->unk16, 0x1800, &rot);
            if (ABS(D_800EC2C4 - -0x1400) < 0x81) {
                if (ABS(D_800EC2CC - -0x1C00) < 0x201) {
                    if (ABS(D_800EC2C8 - -0x1840) < 0x401) {
                        rot.vx = -0x1000;
                        rot.vy = 0;
                        rot.vz = 0;
                        pos.vx = D_800EC2A0_player.x + 0x40;
                        pos.vy = D_800EC2A0_player.y;
                        pos.vz = D_800EC2A0_player.z;
                        e = func_80072280();
                        if (e != 0) {
                            e->rot = rot;
                            e->pos.vx = pos.vx;
                            e->pos.vy = pos.vy;
                            e->pos.vz = pos.vz;
                            e->unk20 = 0x80;
                            e->unk24 = 0x401;
                            e->unk26 = 0x202;
                            Collision_Set_80071EA4(6, e, 0);
                        }
                    }
                }
            }
        }
    }
    return 0;
}
