#include "ctx.h"
#include "roommodel.h"
#include "player.h"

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
    s16 angle;                          // 0x06 bar angle about x, 0 .. 0x1000
    s16 unk8;
    s16 speed;                          // 0x0A added to the angle each frame (sign = direction)
    s16 model;                          // 0x0C room model turned (-1 = off)
    s16 hitRadius;                      // 0x0E distance from a bar that hits Spike, and the hit sphere's radius
    s16 length;                         // 0x10 reach of a bar from its centre
    s16 rangeX;                         // 0x12 the hit test is skipped while |model posX - player posX| exceeds this
} Struct932A8;

extern RoomModel *D_800B4E24_roomModels;
extern Player D_800EC2A0_player;
extern s32 D_800EC2C4_playerPosX;

extern void RotMatrixZYX(Vec8 *, void *);
extern void VectorNormalSS(Vec8 *, Vec8 *);
extern u32 Math_PointToLineXZ_800934D8(Vec2s *, Vec2s *, s16, Vec3l *);
extern Unk8005815CSub *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, void *, void *);

s32 Mechanism_SpinBarXUpdate_80140B84(Struct932A8 *bar) {
    Vec8 rot;
    Vec3l hit;
    Vec2s barPos;
    Vec2s playerPos;
    Unk8005815CSub *shape;
    s16 ang;
    s16 i;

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

    rot.vz = 0;
    rot.vy = 0;
    rot.vx = bar->angle;
    RotMatrixZYX(&rot, (MATRIX *)D_800B4E24_roomModels[bar->model].rotOrMtx);

    if (bar->rangeX < (D_800B4E24_roomModels[bar->model].posX - D_800EC2C4_playerPosX >= 0 ?
        D_800B4E24_roomModels[bar->model].posX - D_800EC2C4_playerPosX :
        D_800EC2C4_playerPosX - D_800B4E24_roomModels[bar->model].posX)) return 0;

    barPos.x = D_800B4E24_roomModels[bar->model].posZ;
    barPos.z = D_800B4E24_roomModels[bar->model].posY;
    playerPos.x = D_800EC2A0_player.posZ;
    playerPos.z = D_800EC2A0_player.posY - D_800EC2A0_player.height / 2;

    for (i = 0; i < 2; i++) {
        ang = bar->angle + (i * 0x400);
        if (ang > 0x1000) ang -= 0x1000;
        if (Math_PointToLineXZ_800934D8(&barPos, &playerPos, -ang, &hit) > bar->length) continue;

        if (hit.d >= bar->hitRadius) continue;
        rot.vx = D_800EC2A0_player.posX - D_800B4E24_roomModels[bar->model].posX;
        rot.vy = D_800EC2A0_player.posY - hit.z;
        rot.vz = D_800EC2A0_player.posZ - hit.x;
        VectorNormalSS(&rot, &rot);

        if (D_800B4E24_roomModels[bar->model].posX < D_800EC2A0_player.posX) i = -1;
        else i = 1;
        shape = Collision_AllocShape_80072280();
        if (shape != 0) {
            shape->unk18 = rot;
            shape->x = D_800EC2A0_player.posX + (i << 6);
            shape->y = D_800EC2A0_player.posY;
            shape->z = D_800EC2A0_player.posZ;
            shape->radius = bar->hitRadius;
            shape->unk24 = 1;
            shape->flags = 0x203;
            Collision_Set_80071EA4(6, shape, 0);
        }
        break;
    }

    return 0;
}
