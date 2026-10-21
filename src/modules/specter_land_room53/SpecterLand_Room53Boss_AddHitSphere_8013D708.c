#include "ctx.h"
#include "player.h"

typedef struct Obj {
    s32 x;
    s32 y;
    s32 z;
    s32 pad[5];
    s16 radius;                         // CollisionShape.radius (arg2)
    s16 height;                         // CollisionShape.height (not written here)
    s16 unk24;
    s16 flags;                          // CollisionShape.flags (0x200)
} Obj;

typedef struct Thing {
    Obj *obj;
    s16 x;
    s16 y;
    s16 z;
} Thing;

extern Player D_800EC2A0_player;

extern Obj *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, Obj *, s32);

void SpecterLand_Room53Boss_AddHitSphere_8013D708(Thing *part, s32 owner, s16 radius) {
    s32 dx;
    s32 dz;
    Obj *obj;

    dx = D_800EC2A0_player.posX - part->x;
    dz = D_800EC2A0_player.posZ - part->z;
    if (((dx * dx) + (dz * dz)) > 0x24000) {
        part->obj = 0;
        return;
    }

    obj = Collision_AllocShape_80072280();
    part->obj = obj;
    if (obj != 0) {
        part->obj->x = part->x;
        part->obj->y = part->y;
        part->obj->z = part->z;
        part->obj->radius = radius;
        part->obj->unk24 = 1;
        part->obj->flags = 0x200;
        Collision_Set_80071EA4(7, part->obj, owner);
    }
}
