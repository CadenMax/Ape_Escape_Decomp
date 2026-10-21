#include "ctx.h"
#include "player.h"
#include "rccar.h"

typedef struct {
    u16 x;
    u16 y;
    s32 a;
} Out;

typedef struct {
    u8 pad0[0x40];
    SVECTOR v40;
} Scratch;

typedef struct {
    u8 pad0[0x80];
    u8 rcSwing;                         // CameraActor.rcSwing
    u8 rcAim;                           // CameraActor.rcAim
} Actor;

extern RCCar D_800F5AE0_rcCar;
extern Player D_800EC2A0_player;
extern u8 D_800E7980_viewMatrix[];
extern u16 D_800E5562_padRightMag;
extern u16 D_800E6996_camCurType;

extern void SetRotMatrix(void *);
extern void SetTransMatrix(void *);
extern s32 RotTransPers(SVECTOR *, Out *, s32 *, s32 *);
extern s32 SquareRoot0(s32);
extern void VectorNormalSS(SVECTOR *, SVECTOR *);
extern void Camera_FollowStep_80049614(Actor *, s32);

void Camera_FollowAimRCCar_8004AA78(Actor *a) {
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

    x = D_800F5AE0_rcCar.posX;
    y = D_800F5AE0_rcCar.posY;
    v.vx = x + D_800F5AE0_rcCar.moveX * 4;
    v.vy = y;
    z = D_800F5AE0_rcCar.posZ;
    v.vz = z + D_800F5AE0_rcCar.moveZ * 4;
    SetRotMatrix(D_800E7980_viewMatrix);
    SetTransMatrix(D_800E7980_viewMatrix);
    d = RotTransPers(&v, &o, &o.a, &o.a);
    if (d <= 0) {
        d = 1;
    }

    dx = x - D_800EC2A0_player.posX;
    dz = z - D_800EC2A0_player.posZ;
    q = 0x2900 / d;
    r = SquareRoot0(dx * dx + dz * dz);
    a->rcSwing = 0;

    if (r > 0x180 && D_800E5562_padRightMag != 0) {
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

        a->rcSwing = u;
    }

    if (D_800E5562_padRightMag > 20) {
        a->rcAim = 1;
    }

    if (D_800E6996_camCurType == 1 && a->rcAim != 0) {
        sp->v40.vx = x - D_800EC2A0_player.posX;
        sp->v40.vy = y - D_800EC2A0_player.posY;
        sp->v40.vz = z - D_800EC2A0_player.posZ;
        VectorNormalSS(&sp->v40, &sp->v40);
    }

    Camera_FollowStep_80049614(a, 0);
}
