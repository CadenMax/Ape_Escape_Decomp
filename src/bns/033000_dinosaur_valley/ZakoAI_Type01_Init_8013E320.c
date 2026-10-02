#include "ctx.h"
#include "zako.h"

typedef struct UnkStruct {
    u8 pad_00[0x20];
    s16 radius;                         // 0x20 CollisionShape.radius
    s16 height;                         // 0x22 CollisionShape.height
    s16 unk24;
    s16 flags;                          // 0x26 CollisionShape.flags
} UnkStruct;

extern s32 D_80141158_type01BombHit;
extern s32 D_8014115C_type01OrbitRadius;
extern UnkStruct D_80141168_type01BodyBox;

extern void Zako_PlaceRandomAroundHome_80056D00(Zako *, s16);
extern void ZakoAI_Type01_PlaceBodyBox_8013DE98(Zako *);
extern void Collision_Set_80071EA4(s32, UnkStruct *, Zako *);
extern void Zako_SpawnType_80056BE4(s32, void *, s32);

void ZakoAI_Type01_Init_8013E320(Zako *z) {
    z->shadowSize = 0x12C;
    z->radius = 0x12C;
    z->viewRadius = 0x258;
    z->collFlags = -0x4000;
    z->turnSpeed = 0x16;
    z->life = 3;
    D_80141158_type01BombHit = 0;
    z->attack = 0;
    z->flags.w = (z->flags.w & ~0x1000) | 0x200;
    Zako_PlaceRandomAroundHome_80056D00(z, z->areaRadius);
    D_8014115C_type01OrbitRadius = 0x3E8;
    z->unkA8 = 0;
    D_80141168_type01BodyBox.radius = 0xA0;
    D_80141168_type01BodyBox.height = 0x118;
    D_80141168_type01BodyBox.unk24 = 1;
    D_80141168_type01BodyBox.flags = -0x7EFD;
    ZakoAI_Type01_PlaceBodyBox_8013DE98(z);
    Collision_Set_80071EA4(5, &D_80141168_type01BodyBox, z);
    z->anim = 0;
    z->animFrame = *z->animTable;
    Zako_SpawnType_80056BE4(0x30, &z->posX, z->slot);
}
