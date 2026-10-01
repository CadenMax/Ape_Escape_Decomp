#include "ctx.h"
#include "zako.h"

typedef struct {
    s32 x, y, z;
    u8 padC[0x14];
    s16 unk20, unk22, unk24, unk26;
} Effect;

extern Effect D_80142CA0_type15BodyShape;
extern SVECTOR D_80142CD8_type15Target;
extern s32 Collision_Set_80071EA4(s32, Effect *, Zako *);
extern void Target_Add_8007CDE8(SVECTOR *);

void ZakoAI_Type15_AddBodyBox_8013D72C(Zako *obj) {
    Effect *effect = &D_80142CA0_type15BodyShape;
    s32 dz = obj->dir.vz;
    s32 dx = obj->dir.vx;

    effect->x = obj->posX + ((dx * 25) >> 6);
    effect->y = obj->posY;
    effect->z = obj->posZ + ((dz * 25) >> 6);
    effect->unk24 = 0;
    effect->unk26 = -0x4000;
    effect->unk20 = 700;
    effect->unk22 = 1436;
    Collision_Set_80071EA4(4, effect, obj);

    D_80142CD8_type15Target.vx = effect->x;
    D_80142CD8_type15Target.vy = effect->y - 718;
    D_80142CD8_type15Target.vz = effect->z;
    Target_Add_8007CDE8(&D_80142CD8_type15Target);
}
