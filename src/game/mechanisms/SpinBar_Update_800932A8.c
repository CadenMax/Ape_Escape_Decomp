#include "ctx.h"
#include "player.h"
#include "roommodel.h"

typedef struct Vec8 {
    s16 vx;                             // SVECTOR vx
    s16 vy;                             // SVECTOR vy
    s16 vz;                             // SVECTOR vz
    s16 unk6;
} Vec8;

typedef struct Vec2s {
    s16 x;
    s16 z;
    s16 unk4;
    s16 unk6;
} Vec2s;

typedef struct Vec3l {
    s32 x;
    s32 z;
    s32 d;
    s32 unkC;
} Vec3l;

typedef struct Unk8005815CSub {
    s32 x;                              // CollisionShape.x
    s32 y;                              // CollisionShape.y
    s32 z;                              // CollisionShape.z
    s32 moveX;                          // CollisionShape.moveX
    s32 moveY;                          // CollisionShape.moveY
    s32 moveZ;                          // CollisionShape.moveZ
    Vec8 unk18;
    s16 radius;                         // CollisionShape.radius
    s16 height;                         // CollisionShape.height
    s16 unk24;
    s16 flags;                          // CollisionShape.flags
} Unk8005815CSub;

typedef struct Struct932A8 {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 angle;                          // bar angle about y, 0 .. 0x1000
    s16 unk8;
    s16 speed;                          // added to angle each frame (sign = direction)
    s16 model;                          // room model turned (-1 = off)
    s16 hitRadius;                      // distance from the bar that hits Spike, and the hit sphere's radius
    s16 length;                         // reach of the bar from its centre
} Struct932A8;

extern RoomModel *D_800B4E24_roomModels;
extern Player D_800EC2A0_player;

extern void RotMatrixZYX(Vec8 *, void *);
extern void VectorNormalSS(Vec8 *, Vec8 *);
extern u32 Math_PointToLineXZ_800934D8(Vec2s *, Vec2s *, s16, Vec3l *);
extern Unk8005815CSub *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, void *, void *);

s32 SpinBar_Update_800932A8(Struct932A8 *bar) {
    Vec8 v;
    Vec3l hit;
    Vec2s center;
    Vec2s pt;
    Unk8005815CSub *p;
    s16 ang;

    if (bar->model < 0) {
        return 0;
    }

    ang = bar->angle + bar->speed;
    bar->angle = ang;

    if (ang > 0x1000) {
        bar->angle = ang - 0x1000;
    } else if (ang < 0) {
        bar->angle = ang + 0x1000;
    }

    v.vz = 0;
    v.vx = 0;
    v.vy = bar->angle;
    RotMatrixZYX(&v, (MATRIX *)D_800B4E24_roomModels[bar->model].rotOrMtx);

    if (D_800B4E24_roomModels[bar->model].posY < D_800EC2A0_player.posY - D_800EC2A0_player.height) {
        return 0;
    }

    if (D_800EC2A0_player.posY < D_800B4E24_roomModels[bar->model].posY) {
        return 0;
    }

    center.x = D_800B4E24_roomModels[bar->model].posX;
    center.z = D_800B4E24_roomModels[bar->model].posZ;
    pt.x = D_800EC2A0_player.posX;
    pt.z = D_800EC2A0_player.posZ;

    if (Math_PointToLineXZ_800934D8(&center, &pt, -bar->angle, &hit) > bar->length) {
        return 0;
    }

    if (hit.d < bar->hitRadius) {
        v.vx = D_800EC2A0_player.posX - hit.x;
        v.vy = D_800EC2A0_player.posY - D_800B4E24_roomModels[bar->model].posY;
        v.vz = D_800EC2A0_player.posZ - hit.z;
        VectorNormalSS(&v, &v);
        p = Collision_AllocShape_80072280();
        if (p != 0) {
            p->unk18 = v;
            p->x = hit.x;
            p->y = D_800B4E24_roomModels[bar->model].posY;
            p->z = hit.z;
            p->radius = bar->hitRadius;
            p->unk24 = 1;
            p->flags = 0x203;
            Collision_Set_80071EA4(6, p, 0);
        }
    }

    return 0;
}
