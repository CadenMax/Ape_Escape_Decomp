#include "ctx.h"
#include "player.h"

typedef struct Obj {
    s32 x;                              // 0x00 CollisionShape.x
    s32 y;                              // 0x04 CollisionShape.y
    s32 z;                              // 0x08 CollisionShape.z
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s16 radius;                         // 0x20 CollisionShape.radius (the radius parameter)
    s16 unk22;
    s16 unk24;
    s16 flags;                          // 0x26 CollisionShape.flags
} Obj;

typedef struct Emitter {
    Obj *shape;                         // 0x00 hit sphere from Collision_AllocShape (0 when Spike is far)
    s16 x;                              // position (FinalGetShockwave / FinalGetOrb pos.vx)
    s16 y;                              // position (FinalGetShockwave / FinalGetOrb pos.vy)
    s16 z;                              // position (FinalGetShockwave / FinalGetOrb pos.vz)
} Emitter;

extern Player D_800EC2A0_player;
extern Obj *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32 arg0, Obj *arg1, s32 arg2);

void FinalGet_AddHitSphere_8013D1FC(Emitter *em, s32 owner, s32 radius, s16 attack, s16 collFlags) {
    s32 dx;
    s32 dz;
    Obj *obj;

    dx = D_800EC2A0_player.posX - em->x;
    dz = D_800EC2A0_player.posZ - em->z;
    if (((dx * dx) + (dz * dz)) > 0x24000) {
        em->shape = 0;
        return;
    }

    obj = Collision_AllocShape_80072280();
    em->shape = obj;

    if (obj != 0) {
        obj->x = em->x;
        em->shape->y = em->y;
        em->shape->z = em->z;
        em->shape->radius = radius;
        em->shape->unk24 = attack | 1;
        em->shape->flags = collFlags;
        Collision_Set_80071EA4(7, em->shape, owner);
    }
}
