#include "ctx.h"
#include "player.h"

typedef struct Box {
    s16 x;                              // box centre x
    s16 y;                              // box base y (y grows down: the box spans y - sizeY .. y)
    s16 z;                              // box centre z
    s16 sizeX;                          // half-width (radius for mode 4)
    s16 sizeY;                          // height above y (the box spans y - sizeY .. y)
    s16 sizeZ;                          // half-depth
} Box;

typedef struct Shape {
    s32 x;                              // CollisionShape.x
    s32 y;                              // CollisionShape.y
    s32 z;                              // CollisionShape.z
    u8 padC[0xC];
    SVECTOR unk18;
    s16 radius;                         // CollisionShape.radius
    u8 pad22[0x2];
    s16 unk24;
    s16 flags;                          // CollisionShape.flags
} Shape;

extern Player D_800EC2A0_player;

extern void VectorNormalSS(SVECTOR *, SVECTOR *);
extern Shape *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, Shape *, s32);

s32 Mechanism_HazardBox_80091E04(s16 dirMode, Box *box, s16 radius) {
    SVECTOR dir;
    VECTOR pos;
    Shape *shape;
    s16 mode;
    s32 size;

    mode = dirMode;

    if (box->x - box->sizeX < D_800EC2A0_player.posX && D_800EC2A0_player.posX < box->x + box->sizeX &&
        box->y > D_800EC2A0_player.posY && box->y - box->sizeY < D_800EC2A0_player.posY &&
        box->z - box->sizeZ < D_800EC2A0_player.posZ && D_800EC2A0_player.posZ < box->z + box->sizeZ) {
        if (dirMode == 5) {
            mode = D_800EC2A0_player.posX < box->x;
        } else if (dirMode == 6) {
            if (D_800EC2A0_player.posZ < box->z) {
                mode = 3;
            } else {
                mode = 2;
            }
        }

        pos.vx = D_800EC2A0_player.posX;
        pos.vy = D_800EC2A0_player.posY;
        pos.vz = D_800EC2A0_player.posZ;
        size = radius;
        dir.vz = 0;
        dir.vy = 0;
        dir.vx = 0;

        switch (mode) {
        case 0:
            dir.vx = 0x1000;
            pos.vx -= 0x40;
            break;
        case 1:
            dir.vx = -0x1000;
            pos.vx += 0x40;
            break;
        case 2:
            dir.vz = 0x1000;
            pos.vz -= 0x40;
            break;
        case 3:
            dir.vz = -0x1000;
            pos.vz += 0x40;
            break;
        case 4:
            dir.vx = D_800EC2A0_player.posX - box->x;
            dir.vy = D_800EC2A0_player.posY - box->y;
            dir.vz = D_800EC2A0_player.posZ - box->z;
            VectorNormalSS(&dir, &dir);
            pos.vx = box->x;
            pos.vy = box->y;
            pos.vz = box->z;
            size = box->sizeX;
            break;
        }

        shape = Collision_AllocShape_80072280();
        if (shape != 0) {
            shape->unk18 = dir;
            shape->x = pos.vx;
            shape->y = pos.vy;
            shape->z = pos.vz;
            shape->unk24 = 1;
            shape->radius = size;
            shape->flags = 0x202;
            Collision_Set_80071EA4(6, shape, 0);
        }
    }

    return 0;
}
