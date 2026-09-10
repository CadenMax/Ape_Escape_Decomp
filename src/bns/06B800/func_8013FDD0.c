#include "ctx.h"

typedef struct {
    int x, y, z;
    unsigned char padC[0x14];
    short field20;
    short field22;
} Effect;

typedef struct {
    unsigned char pad0[0x74];
    SVECTOR *position;
    unsigned char pad78[0x3C];
    Effect *effect;
} Actor;

extern SVECTOR D_801438A8;
extern unsigned char D_800E78A5;
extern void func_8013EC9C(Effect *, int);
extern void func_800590EC(VECTOR *, short, short);

void func_8013FDD0(Actor *actor)
{
    VECTOR position;
    SVECTOR *source = actor->position;
    Effect *effect = actor->effect;
    D_801438A8.vx = effect->x = source->vx;
    D_801438A8.vy = effect->y = source->vy + 190;
    D_801438A8.vz = effect->z = source->vz;
    D_801438A8.vy -= 200;
    func_8013EC9C(effect, 380);
    if (D_800E78A5 >= 2) {
        position.vx = effect->x;
        position.vy = effect->y;
        position.vz = effect->z;
        func_800590EC(&position, effect->field20, effect->field22);
    }
}
