#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    s32 x;                              // 0x00 CollisionShape.x
    s32 y;                              // 0x04 CollisionShape.y
    s32 z;                              // 0x08 CollisionShape.z
    s32 moveX;                          // 0x0C CollisionShape.moveX
    s32 moveY;                          // 0x10 CollisionShape.moveY
    s32 moveZ;                          // 0x14 CollisionShape.moveZ
    s32 unk18;
    s32 unk1C;
    s16 radius;                         // 0x20 CollisionShape.radius
    s16 height;                         // 0x22 CollisionShape.height
    s16 unk24;
    s16 flags;                          // 0x26 CollisionShape.flags
    s32 unk28;
    s32 contact;                        // 0x2C CollisionShape.contact
    s32 unk30;
    s32 unk34;
} Entry;

extern Entry D_80143780_bodyBoxes[];
extern void Collision_Set_80071EA4(s32, Entry *, Zako *);

void DextersIsland_AddBodyBox_8013EF98(Zako *actor, s32 idx) {
    Entry *e;

    e = &D_80143780_bodyBoxes[idx];
    e->x = actor->posX;
    e->y = actor->posY;
    e->z = actor->posZ;
    e->flags = -0x4000;
    e->radius = 0x96;
    e->unk24 = 0;
    e->height = 0xFA;
    actor->hit[0] = (s32)e;
    Collision_Set_80071EA4(4, e, actor);
}
