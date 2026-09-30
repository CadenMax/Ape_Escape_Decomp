#include "ctx.h"

typedef struct {
    s16 x, y, z;
    s16 rx, ry, rz;
} Obj;

typedef struct {
    s16 unk0;
    s16 unk2;
} Obj2;

typedef struct {
    u8 pad0[0x1A];
    SVECTOR unk1A;
    u8 pad22[0x2C - 0x22];
    s32 unk2C;
    u8 pad30[0x40 - 0x30];
    s32 unk40;
} Cam;

typedef struct {
    s16 x0, y0, z0, pad0;
    s16 x1, y1, z1, pad1;
} Scr;

extern void SpecterLand_RideGetNode_8013FA8C(Obj **, Obj2 **);
extern s32 func_80030200(SVECTOR *, SVECTOR *);
extern s32 Math_AngleXZ_80046360(s32, s32);
extern void func_8002FCE0(SVECTOR *, MATRIX *);
extern void Matrix_RotateY_80014770(s32, MATRIX *);
extern void func_800300D0(MATRIX *, SVECTOR *, SVECTOR *);
extern void Camera_EaseAt_80047578(Cam *, s32, s32, s32);
extern void Camera_EaseEye_80047484(Cam *, s32, s32, s32);

// Follow camera while riding (Game.unk8158 == 2, rooms 0x48-0x4C): eye and target behind the ride's current path node, with a roll (cam unk2C) that follows the turn.
void SpecterLand_RideCamFollow_8013D000(Cam *cam) {
    Scr *sc = (Scr *)0x1F800000;
    SVECTOR v;
    SVECTOR ang;
    SVECTOR d;
    MATRIX m;
    Obj *a;
    Obj2 *b;
    s32 t;
    s32 x;

    SpecterLand_RideGetNode_8013FA8C(&a, &b);
    v.vx = a->rx;
    v.vy = a->ry;
    v.vz = a->rz;
    func_80030200(&v, &v);
    t = Math_AngleXZ_80046360(-a->rx, -a->rz) + 0x1000;
    cam->unk40 = t % 0x1000;
    ang.vx = -(a->rx << 12) / 36000;
    ang.vy = -(a->ry << 12) / 36000;
    ang.vz = -(a->rz << 12) / 36000;
    func_8002FCE0(&ang, &m);
    Matrix_RotateY_80014770(0x400, &m);
    d.vx = 0;
    d.vy = 0;
    d.vz = -0x1000;
    func_800300D0(&m, &d, &d);
    sc->x1 = a->x + d.vx / 4;
    sc->y1 = a->y + d.vy / 3 - 0x12C;
    sc->z1 = a->z + d.vz / 4;
    Camera_EaseAt_80047578(cam, 4, 2, 4);
    sc->x0 = a->x - d.vx / 3;
    sc->y0 = a->y - d.vy / 3 - 0x226;
    sc->y0 += b->unk2 / 2;
    sc->z0 = a->z - d.vz / 3;
    Camera_EaseEye_80047484(cam, 2, 4, 2);
    x = -((d.vz * cam->unk1A.vx - d.vx * cam->unk1A.vz) >> 12) / 8;
    x = (x < -10) ? -10 : (x > 10) ? 10 : x;
    cam->unk2C = cam->unk2C * 7 / 8 + x;
    cam->unk2C = (cam->unk2C < -0x2BC) ? -0x2BC : (cam->unk2C > 0x2BC) ? 0x2BC : cam->unk2C;
    cam->unk1A = d;
}
