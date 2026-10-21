#include "ctx.h"
#include "player.h"
#include "game.h"
#include "roomobj.h"

typedef struct Eff {
    VECTOR pos;
    u8 pad10[8];
    SVECTOR rot;
    s16 radius;                         // 0x20 CollisionShape.radius
    u8 pad22[2];
    s16 unk24;
    s16 flags;                          // 0x26 CollisionShape.flags
} Eff;

extern Game D_800EC410_game;
extern Player D_800EC2A0_player;
extern Eff *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, Eff *, s32);
#define ABS(x) __builtin_abs(x)

s32 Mechanism_SideHazardUpdate_80144280(Mechanism *e) {
    u8 unused[16];
    SVECTOR rot;
    VECTOR pos;
    RoomObj *obj;
    Eff *shape;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    if (obj->sizeX >= ABS(D_800EC2A0_player.posX - obj->x)) {
        if (obj->sizeZ >= ABS(D_800EC2A0_player.posZ - obj->z)) {
            if (ABS((D_800EC2A0_player.posY - D_800EC2A0_player.height / 2) - (obj->y - obj->sizeY / 2)) <= obj->sizeY / 2 + D_800EC2A0_player.height / 2) {
                rot.vy = 0;
                rot.vz = 0;

                if (D_800EC2A0_player.posX < obj->x) {
                    rot.vx = -0x1000;
                    pos.vx = D_800EC2A0_player.posX + 0x40;
                } else {
                    rot.vx = 0x1000;
                    pos.vx = D_800EC2A0_player.posX - 0x40;
                }

                pos.vy = D_800EC2A0_player.posY;
                pos.vz = D_800EC2A0_player.posZ;
                shape = Collision_AllocShape_80072280();
                if (shape != 0) {
                    shape->rot = rot;
                    shape->pos.vx = pos.vx;
                    shape->pos.vy = pos.vy;
                    shape->pos.vz = pos.vz;
                    shape->radius = 0x80;
                    shape->unk24 = 1;
                    shape->flags = 0x202;
                    Collision_Set_80071EA4(6, shape, 0);
                }
            }
        }
    }

    return 0;
}
