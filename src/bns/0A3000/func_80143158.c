#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u8 padC[0x38 - 0xC];
} Unk56;

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0x18 - 4];
} Unk24;

typedef struct {
    u8 unk0;
    u8 pad1[0x8100 - 1];
    s32 unk8100;
    u8 pad8104[0x8214 - 0x8104];
    Unk56 *unk8214;
    u8 pad8218[0x10];
    Unk24 *unk8228;
} Main;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u8 padA[0xC];
    s16 unk16;
} Ctrl;

typedef struct {
    SVECTOR rot;
    s32 x, y, z;
} Spawn;

typedef struct {
    s32 x, y, z;
    u8 padC[0xC];
    SVECTOR rot;
    s16 unk20;
    u8 pad22[2];
    s16 unk24;
    s16 unk26;
} Eff;

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Player;

extern Main D_800EC410;
extern u16 D_800AE9D0;
extern s32 D_800EC2C4;
extern s32 D_800EC2CC;
extern Player D_800EC2A0_player;

extern void EventCam_Start_8004D3BC(s32);
extern void Sound_StopSE_80088144(s32, s32);
extern void func_8006F2D4(SVECTOR *, SVECTOR *, s32);
extern void func_80087C0C(s32, s32, s32, void *);
extern Eff *func_80072280(void);
extern void Collision_Set_80071EA4(s32, Eff *, s32);
extern void Sound_PlaySE_800878D0(s32);

s32 func_80143158(Ctrl *p) {
    SVECTOR a;
    SVECTOR b;
    Spawn s;
    Unk56 *sp;
    Eff *e;
    Unk24 *u;
    s32 i;

    sp = &D_800EC410.unk8214[p->unk4];
    switch (p->unk2) {
    case 0:
        u = &D_800EC410.unk8228[p->unk8];
        if (u->unk2 == 1) {
            p->unk2 = 1;
            p->unk6 = 0;
            EventCam_Start_8004D3BC(0);
            D_800EC410.unk8100 = 7;
            Sound_StopSE_80088144(0x66, p->unk16);
        }
        a.vz = b.vz = sp->z;
        a.vy = b.vy = sp->y - sp->unk8 + 0x80;
        a.vx = sp->x + (sp->unk6 - 0xC0);
        b.vx = sp->x - (sp->unk6 - 0xC0);
        func_8006F2D4(&a, &b, D_800EC410.unk0 * ((u16)(D_800AE9D0 = D_800AE9D0 * 5 + 1) >> 8));
        func_8006F2D4(&a, &b, D_800EC410.unk0 * ((u16)(D_800AE9D0 = D_800AE9D0 * 5 + 1) >> 8));
        s.rot.vx = sp->x;
        s.rot.vy = sp->y - sp->unk8 + 0x80;
        s.rot.vz = sp->z;
        func_80087C0C(0x66, p->unk16, 0x1800, &s);
        if (((D_800EC2C4 - sp->x) < 0 ? -(D_800EC2C4 - sp->x) : (D_800EC2C4 - sp->x)) <= sp->unk6 &&
            ((D_800EC2CC - sp->z) < 0 ? -(D_800EC2CC - sp->z) : (D_800EC2CC - sp->z)) <= sp->unkA) {
            s.rot.vy = 0;
            s.rot.vx = 0;
            s.rot.vz = -0x1000;
            s.x = D_800EC2A0_player.unk24;
            s.y = D_800EC2A0_player.unk28;
            s.z = D_800EC2A0_player.unk2C + 0x40;
            e = func_80072280();
            if (e != 0) {
                e->rot = s.rot;
                e->x = s.x;
                e->y = s.y;
                e->z = s.z;
                e->unk20 = 0x80;
                e->unk24 = 0x401;
                e->unk26 = 0x202;
                Collision_Set_80071EA4(6, e, 0);
            }
        }
        break;
    case 1:
        if (++p->unk6 > 0x48) {
            p->unk6 = 0;
            p->unk2 = 2;
            break;
        }
        if (p->unk6 % 9 == 0) {
            Sound_PlaySE_800878D0(0x75);
        }
        for (i = 0; i < 8 - p->unk6 / 9; i++) {
            a.vx = b.vx = 0x800;
            a.vz = -0x600;
            b.vz = -0xA00;
            a.vy = b.vy = -0x5A00 - ((i + 1) << 10) / 9;
            func_8006F2D4(&a, &b, D_800EC410.unk0 * ((u16)(D_800AE9D0 = D_800AE9D0 * 5 + 1) >> 8));
            func_8006F2D4(&a, &b, D_800EC410.unk0 * ((u16)(D_800AE9D0 = D_800AE9D0 * 5 + 1) >> 8));
        }
        break;
    case 2:
        break;
    }
    return 0;
}
