#include "ctx.h"

typedef struct UnkStruct800722EC {
    s32 unk0;                           // probably CollisionShape.x (0x00): the pool entry is a CollisionShape (callers register it with Collision_Set_80071EA4, Collision_Update_800724DC frees n->shape through Collision_FreeShape_80072334) but this file uses no field
    s32 unk4;                           // probably CollisionShape.y (0x04): the pool entry is a CollisionShape (callers register it with Collision_Set_80071EA4, Collision_Update_800724DC frees n->shape through Collision_FreeShape_80072334) but this file uses no field
    s32 unk8;                           // probably CollisionShape.z (0x08): the pool entry is a CollisionShape (callers register it with Collision_Set_80071EA4, Collision_Update_800724DC frees n->shape through Collision_FreeShape_80072334) but this file uses no field
    s32 unkC;                           // probably CollisionShape.moveX (0x0C): the pool entry is a CollisionShape (callers register it with Collision_Set_80071EA4, Collision_Update_800724DC frees n->shape through Collision_FreeShape_80072334) but this file uses no field
    s32 unk10;                          // probably CollisionShape.moveY (0x10): the pool entry is a CollisionShape (callers register it with Collision_Set_80071EA4, Collision_Update_800724DC frees n->shape through Collision_FreeShape_80072334) but this file uses no field
    s32 unk14;                          // probably CollisionShape.moveZ (0x14): the pool entry is a CollisionShape (callers register it with Collision_Set_80071EA4, Collision_Update_800724DC frees n->shape through Collision_FreeShape_80072334) but this file uses no field
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;                          // probably CollisionShape.radius (0x20): the pool entry is a CollisionShape (callers register it with Collision_Set_80071EA4, Collision_Update_800724DC frees n->shape through Collision_FreeShape_80072334) but this file uses no field
    s16 unk22;                          // probably CollisionShape.height (0x22): the pool entry is a CollisionShape (callers register it with Collision_Set_80071EA4, Collision_Update_800724DC frees n->shape through Collision_FreeShape_80072334) but this file uses no field
    s16 unk24;
    s16 unk26;                          // probably CollisionShape.flags (0x26): the pool entry is a CollisionShape (callers register it with Collision_Set_80071EA4, Collision_Update_800724DC frees n->shape through Collision_FreeShape_80072334) but this file uses no field
    s16 unk28;
    s16 unk2A;                          // probably CollisionShape.life (0x2A): the pool entry is a CollisionShape (callers register it with Collision_Set_80071EA4, Collision_Update_800724DC frees n->shape through Collision_FreeShape_80072334) but this file uses no field
    s32 unk2C;                          // probably CollisionShape.contact (0x2C): the pool entry is a CollisionShape (callers register it with Collision_Set_80071EA4, Collision_Update_800724DC frees n->shape through Collision_FreeShape_80072334) but this file uses no field
    s32 unk30;
} UnkStruct800722EC;

s32 Collision_ClearShape_800722EC(UnkStruct800722EC *shape) {
    shape->unk0 = 0;
    shape->unk4 = 0;
    shape->unk8 = 0;
    shape->unkC = 0;
    shape->unk10 = 0;
    shape->unk14 = 0;
    shape->unk20 = 0;
    shape->unk22 = 0;
    shape->unk24 = 0;
    shape->unk26 = 0;
    shape->unk2A = 0;
    shape->unk2C = 0;
    shape->unk30 = 0;
    shape->unk1C = 0;
    shape->unk1A = 0;
    shape->unk18 = 0;
    return 0;
}
