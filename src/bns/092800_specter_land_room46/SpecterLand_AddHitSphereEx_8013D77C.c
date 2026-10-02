#include "ctx.h"
#include "player.h"

typedef struct Obj {
    s32 x;
    s32 y;
    s32 z;
    s32 unk0C;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s16 radius;                         // CollisionShape.radius
    s16 unk22;
    s16 unk24;
    s16 flags;                          // CollisionShape.flags
} Obj;

typedef struct Holder {
    Obj *obj;
    s16 x;
    s16 y;
    s16 z;
} Holder;

extern Player D_800EC2A0_player;
extern Obj *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, Obj *, s32);

void SpecterLand_AddHitSphereEx_8013D77C(Holder *h, s32 arg1, s32 arg2, s16 arg3, s16 arg4) {
    s32 dx;
    s32 dz;

    dx = D_800EC2A0_player.posX - h->x;
    dz = D_800EC2A0_player.posZ - h->z;
    if (((dx * dx) + (dz * dz)) > 0x24000) {
        h->obj = 0;
        return;
    }
    h->obj = Collision_AllocShape_80072280();
    if (h->obj != 0) {
        h->obj->x = h->x;
        h->obj->y = h->y;
        h->obj->z = h->z;
        h->obj->radius = arg2;
        h->obj->unk24 = arg3 | 1;
        h->obj->flags = arg4;
        Collision_Set_80071EA4(7, h->obj, arg1);
    }
}
