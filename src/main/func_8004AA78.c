#include "ctx.h"

typedef struct {
    u16 x;
    u16 y;
    s32 a;
} Out;

typedef struct {
    u8 pad0[0x24];
    s32 x;
    s32 y;
    s32 z;
    s32 vx;
    s32 vy;
    s32 vz;
} Unk800F5AE0;

typedef struct {
    u8 pad0[0x24];
    s32 x;
    s32 y;
    s32 z;
} Unk800EC2A0;

typedef struct {
    u8 pad0[0x40];
    SVECTOR v40;
} Scratch;

typedef struct {
    u8 pad0[0x80];
    u8 unk80;
    u8 unk81;
} Actor;

extern Unk800F5AE0 D_800F5AE0_rcCar;
extern Unk800EC2A0 D_800EC2A0_player;
extern u8 D_800E7980_viewMatrix[];
extern u16 D_800E5562;
extern u16 D_800E6996;

extern void func_8002FB20(void *);
extern void func_8002FB50(void *);
extern s32 func_80031350(SVECTOR *, Out *, s32 *, s32 *);
extern s32 func_800303E0(s32);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern void func_80049614(Actor *, s32);

void func_8004AA78(Actor *a) {
    Scratch *sp = (Scratch *)0x1F800000;
    SVECTOR v;
    Out o;
    s16 x;
    s16 y;
    s16 z;
    s32 d;
    s32 dx;
    s32 dz;
    s32 q;
    s32 t;
    s32 u;
    s32 r;

    x = D_800F5AE0_rcCar.x;
    y = D_800F5AE0_rcCar.y;
    v.vx = x + D_800F5AE0_rcCar.vx * 4;
    v.vy = y;
    z = D_800F5AE0_rcCar.z;
    v.vz = z + D_800F5AE0_rcCar.vz * 4;
    func_8002FB20(D_800E7980_viewMatrix);
    func_8002FB50(D_800E7980_viewMatrix);
    d = func_80031350(&v, &o, &o.a, &o.a);
    if (d <= 0) {
        d = 1;
    }
    dx = x - D_800EC2A0_player.x;
    dz = z - D_800EC2A0_player.z;
    q = 0x2900 / d;
    r = func_800303E0(dx * dx + dz * dz);
    a->unk80 = 0;
    if (r > 0x180 && D_800E5562 != 0) {
        t = q + 0x10;
        if (t > 0) {
            u = 0x28;
            if (t < 0x29) {
                u = t;
            }
        } else {
            u = 1;
        }
        t = u * 0x28 / 32;
        if (t >= 0x10) {
            u = 0x28;
            if (t < 0x29) {
                u = t;
            }
        } else {
            u = 0x10;
        }
        a->unk80 = u;
    }
    if (D_800E5562 > 20) {
        a->unk81 = 1;
    }
    if (D_800E6996 == 1 && a->unk81 != 0) {
        sp->v40.vx = x - D_800EC2A0_player.x;
        sp->v40.vy = y - D_800EC2A0_player.y;
        sp->v40.vz = z - D_800EC2A0_player.z;
        func_80030200(&sp->v40, &sp->v40);
    }
    func_80049614(a, 0);
}
