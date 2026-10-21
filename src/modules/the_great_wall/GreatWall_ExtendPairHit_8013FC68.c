#include "ctx.h"
#include "player.h"

typedef struct PosXYZ {
    s16 x;
    s16 y;
    s16 z;
} PosXYZ;

typedef struct Actor8013 {
    s32 x; // 0x00
    s32 y; // 0x04
    s32 z; // 0x08
    s32 moveX;                          // 0x0C CollisionShape.moveX
    s32 moveY;                          // 0x10 CollisionShape.moveY
    s32 moveZ;                          // 0x14 CollisionShape.moveZ
    SVECTOR rot; // 0x18
    s16 radius;                         // 0x20 CollisionShape.radius
    s16 height;                         // 0x22 CollisionShape.height
    s16 unk24;
    s16 flags;                          // 0x26 CollisionShape.flags
} Actor8013;

extern Player D_800EC2A0_player;
extern Actor8013 *Collision_AllocShape_80072280(s32, s32, s32, s32);
extern void Collision_Set_80071EA4(s32, Actor8013 *, s32);

s32 GreatWall_ExtendPairHit_8013FC68(s16 arg0, PosXYZ *pos, s32 side, s32 arg3) {
    s32 half;
    s32 zpos;
    s16 ypos;
    Actor8013 *shape;
    SVECTOR rot;

    if (arg3 != 0x100 && arg0 == 0x1000) {
        half = arg3 / 8;
        zpos = pos->z + side * half;

        if ((pos->x - 0x300) < D_800EC2A0_player.posX && D_800EC2A0_player.posX < (pos->x + 0x300)) {
            ypos = pos->y;
            if (D_800EC2A0_player.posY < (ypos + 0x40) && (ypos - 0x200) < D_800EC2A0_player.posY &&
                ((zpos - half) - 0x40) < D_800EC2A0_player.posZ && D_800EC2A0_player.posZ < (zpos + half + 0x40)) {
                rot.vx = rot.vy = 0;
                rot.vz = side << 12;
                shape = Collision_AllocShape_80072280(D_800EC2A0_player.posX, ypos, zpos, half);
                if (shape != 0) {
                    shape->rot = rot;
                    shape->x = D_800EC2A0_player.posX;
                    shape->y = D_800EC2A0_player.posY - 0x80;
                    shape->z = D_800EC2A0_player.posZ - (side << 7);
                    shape->radius = 0x80;
                    shape->unk24 = 1;
                    shape->flags = 0x202;
                    Collision_Set_80071EA4(6, shape, 0);
                    return 0;
                }
            }
        }
    }

    return 0;
}
