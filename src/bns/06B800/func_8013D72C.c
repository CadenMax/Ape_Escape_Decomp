#include "ctx.h"

typedef struct {
    u8 pad0[0x24];
    s32 x, y, z;
    u8 pad30[0x30];
    s16 dx, dy, dz;
} Object;

typedef struct {
    s32 x, y, z;
    u8 padC[0x14];
    s16 unk20, unk22, unk24, unk26;
} Effect;

extern Effect D_80142CA0;
extern SVECTOR D_80142CD8;
extern s32 Collision_Set_80071EA4(s32, Effect *, Object *);
extern void func_8007CDE8(SVECTOR *);

void func_8013D72C(Object *obj) {
    Effect *effect = &D_80142CA0;
    s32 dz = obj->dz;
    s32 dx = obj->dx;

    effect->x = obj->x + ((dx * 25) >> 6);
    effect->y = obj->y;
    effect->z = obj->z + ((dz * 25) >> 6);
    effect->unk24 = 0;
    effect->unk26 = -0x4000;
    effect->unk20 = 700;
    effect->unk22 = 1436;
    Collision_Set_80071EA4(4, effect, obj);

    D_80142CD8.vx = effect->x;
    D_80142CD8.vy = effect->y - 718;
    D_80142CD8.vz = effect->z;
    func_8007CDE8(&D_80142CD8);
}
