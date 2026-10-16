#include "ctx.h"

typedef struct UnkStruct8013 {
    u8 unk00[0x20];
    s16 radius;                         // CollisionShape radius
    s16 height;                         // CollisionShape height
    s16 unk24;
    s16 flags;                          // CollisionShape flags (-0x4000 = bits 14 and 15)
} UnkStruct8013;

extern UnkStruct8013 D_80143170_type52Collider;

extern void ZakoAI_Type52_UpdateCollider_8013F844(void);
extern void Collision_Set_80071EA4(s32 arg0, UnkStruct8013 *arg1, s32 arg2);

void ZakoAI_Type52_RegisterCollider_8013F8A4(s32 owner) {
    D_80143170_type52Collider.flags = -0x4000;
    D_80143170_type52Collider.radius = 0x258;
    D_80143170_type52Collider.unk24 = 0;
    D_80143170_type52Collider.height = 0x320;
    ZakoAI_Type52_UpdateCollider_8013F844();
    Collision_Set_80071EA4(4, &D_80143170_type52Collider, owner);
}
