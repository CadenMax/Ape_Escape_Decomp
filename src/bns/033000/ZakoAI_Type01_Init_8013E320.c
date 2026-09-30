#include "ctx.h"
#include "zako.h"

typedef struct UnkStruct {
    u8 pad_00[0x20];
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
} UnkStruct;

extern s32 D_80141158_type01BombHit;
extern s32 D_8014115C_type01OrbitRadius;
extern UnkStruct D_80141168_type01BodyBox;

extern void Zako_PlaceRandomAroundHome_80056D00(Zako *, s16);
extern void ZakoAI_Type01_PlaceBodyBox_8013DE98(Zako *);
extern void Collision_Set_80071EA4(s32, UnkStruct *, Zako *);
extern void Zako_SpawnType_80056BE4(s32, void *, s32);

void ZakoAI_Type01_Init_8013E320(Zako *arg0) {
    arg0->shadowSize = 0x12C;
    arg0->radius = 0x12C;
    arg0->viewRadius = 0x258;
    arg0->collFlags = -0x4000;
    arg0->turnSpeed = 0x16;
    arg0->life = 3;
    D_80141158_type01BombHit = 0;
    arg0->attack = 0;
    arg0->flags.w = (arg0->flags.w & ~0x1000) | 0x200;
    Zako_PlaceRandomAroundHome_80056D00(arg0, arg0->areaRadius);
    D_8014115C_type01OrbitRadius = 0x3E8;
    arg0->unkA8 = 0;
    D_80141168_type01BodyBox.unk20 = 0xA0;
    D_80141168_type01BodyBox.unk22 = 0x118;
    D_80141168_type01BodyBox.unk24 = 1;
    D_80141168_type01BodyBox.unk26 = -0x7EFD;
    ZakoAI_Type01_PlaceBodyBox_8013DE98(arg0);
    Collision_Set_80071EA4(5, &D_80141168_type01BodyBox, arg0);
    arg0->anim = 0;
    arg0->animFrame = *arg0->animTable;
    Zako_SpawnType_80056BE4(0x30, &arg0->posX, arg0->slot);
}
