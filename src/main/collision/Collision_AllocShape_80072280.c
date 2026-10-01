#include "ctx.h"

typedef struct Struct800BD260 {
    u8 unk0[0x38];
} Struct800BD260;

typedef struct Vec8f {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Vec8f;

typedef struct Unk8005815CSub2 {
    s32 unk0;                           // probably CollisionShape.x (0x00): the pool entry is a CollisionShape (callers register it with Collision_Set_80071EA4, Collision_Update_800724DC frees n->shape through Collision_FreeShape_80072334) but this file uses no field
    s32 unk4;                           // probably CollisionShape.y (0x04): the pool entry is a CollisionShape (callers register it with Collision_Set_80071EA4, Collision_Update_800724DC frees n->shape through Collision_FreeShape_80072334) but this file uses no field
    s32 unk8;                           // probably CollisionShape.z (0x08): the pool entry is a CollisionShape (callers register it with Collision_Set_80071EA4, Collision_Update_800724DC frees n->shape through Collision_FreeShape_80072334) but this file uses no field
    s32 unkC;                           // probably CollisionShape.moveX (0x0C): the pool entry is a CollisionShape (callers register it with Collision_Set_80071EA4, Collision_Update_800724DC frees n->shape through Collision_FreeShape_80072334) but this file uses no field
    s32 unk10;                          // probably CollisionShape.moveY (0x10): the pool entry is a CollisionShape (callers register it with Collision_Set_80071EA4, Collision_Update_800724DC frees n->shape through Collision_FreeShape_80072334) but this file uses no field
    s32 unk14;                          // probably CollisionShape.moveZ (0x14): the pool entry is a CollisionShape (callers register it with Collision_Set_80071EA4, Collision_Update_800724DC frees n->shape through Collision_FreeShape_80072334) but this file uses no field
    Vec8f unk18;
    s16 unk20;                          // probably CollisionShape.radius (0x20): the pool entry is a CollisionShape (callers register it with Collision_Set_80071EA4, Collision_Update_800724DC frees n->shape through Collision_FreeShape_80072334) but this file uses no field
    s16 unk22;                          // probably CollisionShape.height (0x22): the pool entry is a CollisionShape (callers register it with Collision_Set_80071EA4, Collision_Update_800724DC frees n->shape through Collision_FreeShape_80072334) but this file uses no field
    s16 unk24;
    s16 unk26;                          // probably CollisionShape.flags (0x26): the pool entry is a CollisionShape (callers register it with Collision_Set_80071EA4, Collision_Update_800724DC frees n->shape through Collision_FreeShape_80072334) but this file uses no field
} Unk8005815CSub2;

extern Struct800BD260 D_800BD260_hitShapes[];
extern s16 D_800BEE60_hitShapeUsed[];
extern void Collision_ClearShape_800722EC(Struct800BD260 *);

Unk8005815CSub2 *Collision_AllocShape_80072280(void) {
    s32 i;
    s16 val;
    s16 *q;
    Struct800BD260 *p;

    i = 0;
    val = 1;
    p = D_800BD260_hitShapes;
    q = D_800BEE60_hitShapeUsed;
    while (i < 0x80) {
        i++;
        if (*q < 0) {
            *q = val;
            Collision_ClearShape_800722EC(p);
            return (Unk8005815CSub2 *)p;
        }
        p++;
        q++;
    }
    return 0;
}
