#include "ctx.h"

typedef struct Unk80059A74Sub {
    s32 x;                              // shape position
    s32 y;
    s32 z;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s16 radius;                         // sphere radius (arg1)
    s16 unk22;
    s16 unk24;                          // probably the attack word (as Zako.attack): arg2 (callers pass 0x600, 1, 0); Collision_UpdateAttack_800780E8 shifts a type-6 shape's +0x24 << 12 into the contact word of the body it hits
    s16 flags;                          // CollisionShape.flags (arg3; callers pass 0, 0x200, 0x102, 0x201)
} Unk80059A74Sub;

typedef struct Unk80059A74 {
    Unk80059A74Sub *shape;              // hit shape allocated here (Collision_AllocShape_80072280)
    void *owner;                        // owner, passed to Collision_Set_80071EA4
    s8 pad8[0x14];
    s16 x;                              // weapon position
    s16 y;                              // weapon position
    s16 z;                              // weapon position
} Unk80059A74;

extern Unk80059A74Sub *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, void *, void *);

void Weapon_AddHitSphere_80059A74(Unk80059A74 *w, s16 arg1, s16 arg2, s16 arg3) {
    Unk80059A74Sub *p;

    p = Collision_AllocShape_80072280();
    w->shape = p;
    if (p != 0) {
        p->x = w->x;
        w->shape->y = w->y - 0x40;
        w->shape->z = w->z;
        w->shape->radius = arg1;
        w->shape->unk24 = arg2;
        w->shape->flags = arg3;
        Collision_Set_80071EA4(6, w->shape, w->owner);
    }
}
