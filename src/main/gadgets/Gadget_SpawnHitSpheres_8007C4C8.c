#include "ctx.h"
#include "player.h"
#include "gadget.h"

typedef struct Unk8005815CSub {
    s32 x;                              // CollisionShape.x (position)
    s32 y;                              // CollisionShape.y
    s32 z;                              // CollisionShape.z
    s32 moveX;                          // CollisionShape.moveX (velocity)
    s32 moveY;                          // CollisionShape.moveY
    s32 moveZ;                          // CollisionShape.moveZ
    SVECTOR unk18;                      // set to the player's dir here; include/collision.h keeps it as pad18
    s16 radius;                         // CollisionShape.radius (radius)
    s16 height;                         // CollisionShape.height (height)
    s16 unk24;
    s16 flags;                          // CollisionShape.flags (collision flags)
} Unk8005815CSub;

extern Player D_800EC2A0_player;
extern Gadgets D_800F51E0_gadgets;

extern Unk8005815CSub *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, void *, void *);

// arg0 is unused (Player_RunStateScript passes &sv). The two spheres sit between the u.stunClub inner and outer points, 1/8 and 5/8 of the way out; the first is 0x20 wider.
void Gadget_SpawnHitSpheres_8007C4C8(s32 arg0, s16 radius, s16 arg2, s16 collFlags) {
    Unk8005815CSub *shape;

    shape = Collision_AllocShape_80072280();
    if (shape != 0) {
        shape->x = (D_800F51E0_gadgets.u.stunClub.outer.vx + D_800F51E0_gadgets.u.stunClub.inner.vx * 7) >> 3;
        shape->y = (D_800F51E0_gadgets.u.stunClub.outer.vy + D_800F51E0_gadgets.u.stunClub.inner.vy * 7) >> 3;
        shape->z = (D_800F51E0_gadgets.u.stunClub.outer.vz + D_800F51E0_gadgets.u.stunClub.inner.vz * 7) >> 3;
        shape->radius = radius + 0x20;
        shape->unk18 = D_800EC2A0_player.dir;
        shape->unk24 = arg2;
        shape->flags = collFlags;
        D_800F51E0_gadgets.u.stunClub.hitA = shape;
        Collision_Set_80071EA4(6, shape, &D_800EC2A0_player);
    }
    shape = Collision_AllocShape_80072280();
    if (shape != 0) {
        shape->x = (D_800F51E0_gadgets.u.stunClub.outer.vx * 5 + D_800F51E0_gadgets.u.stunClub.inner.vx * 3) >> 3;
        shape->y = (D_800F51E0_gadgets.u.stunClub.outer.vy * 5 + D_800F51E0_gadgets.u.stunClub.inner.vy * 3) >> 3;
        shape->z = (D_800F51E0_gadgets.u.stunClub.outer.vz * 5 + D_800F51E0_gadgets.u.stunClub.inner.vz * 3) >> 3;
        shape->radius = radius;
        shape->unk18 = D_800EC2A0_player.dir;
        shape->unk24 = arg2;
        shape->flags = collFlags;
        D_800F51E0_gadgets.u.stunClub.hitB = shape;
        Collision_Set_80071EA4(6, shape, &D_800EC2A0_player);
    }
}
