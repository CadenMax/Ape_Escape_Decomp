#include "ctx.h"
#include "player.h"

typedef struct Obj {
    s32 x;
    s32 y;
    s32 z;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s16 radius;                         // CollisionShape.radius
    s16 unk22;
    s16 unk24;
    s16 flags;                          // CollisionShape.flags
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

void ZakoAI_Type6C_BeamHitSphere_8013DB34(Emitter *em, s32 owner, s32 radius, s16 collFlags) {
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
        em->obj->unk24 = 1;
        em->obj->flags = collFlags;
        Collision_Set_80071EA4(7, em->obj, owner);
    }
}
