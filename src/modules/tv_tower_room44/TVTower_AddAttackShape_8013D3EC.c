#include "ctx.h"
#include "player.h"

typedef struct Obj {
    s32 x;
    s32 y;
    s32 z;
    s32 moveX;                          // CollisionShape.moveX (not used here)
    s32 moveY;                          // CollisionShape.moveY (not used here)
    s32 moveZ;                          // CollisionShape.moveZ (not used here)
    s32 unk18;
    s32 unk1C;
    s16 radius;                         // CollisionShape.radius (the radius parameter)
    s16 height;                         // CollisionShape.height (not written here)
    s16 unk24;
    s16 flags;                          // CollisionShape.flags (the collFlags parameter)
} Obj;

typedef struct Emitter {
    Obj *obj;
    s16 x;
    s16 y;
    s16 z;
} Emitter;

extern Player D_800EC2A0_player;
extern Obj *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, Obj *, s32);

void TVTower_AddAttackShape_8013D3EC(Emitter *em, s32 owner, s32 radius, s16 hitWord, s16 collFlags) {
    s32 dx;
    s32 dz;
    Obj *obj;

    dx = D_800EC2A0_player.posX - em->x;
    dz = D_800EC2A0_player.posZ - em->z;
    if (((dx * dx) + (dz * dz)) > 0x24000) {
        em->obj = 0;
        return;
    }

    obj = Collision_AllocShape_80072280();
    em->obj = obj;
    if (obj != 0) {
        obj->x = em->x;
        em->obj->y = em->y;
        em->obj->z = em->z;
        em->obj->radius = radius;
        em->obj->unk24 = hitWord | 1;
        em->obj->flags = collFlags;
        Collision_Set_80071EA4(7, em->obj, owner);
    }
}
