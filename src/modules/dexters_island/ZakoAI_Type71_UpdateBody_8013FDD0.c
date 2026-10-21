#include "ctx.h"
#include "zako.h"

typedef struct {
    int x, y, z;
    unsigned char padC[0x14];
    short field20;
    short field22;
} Effect;

extern SVECTOR D_801438A8_type71Target;
extern unsigned char D_800E78A5_zakoAreaDisp;
extern void DextersIsland_DrawShadow_8013EC9C(Effect *, int);
extern void Zako_DebugDrawBox_800590EC(VECTOR *, short, short);

void ZakoAI_Type71_UpdateBody_8013FDD0(Zako *actor)
{
    VECTOR position;
    SVECTOR *source = (SVECTOR *)actor->attach0;
    Effect *effect = (Effect *)actor->hit[0];
    D_801438A8_type71Target.vx = effect->x = source->vx;
    D_801438A8_type71Target.vy = effect->y = source->vy + 190;
    D_801438A8_type71Target.vz = effect->z = source->vz;
    D_801438A8_type71Target.vy -= 200;
    DextersIsland_DrawShadow_8013EC9C(effect, 380);

    if (D_800E78A5_zakoAreaDisp >= 2) {
        position.vx = effect->x;
        position.vy = effect->y;
        position.vz = effect->z;
        Zako_DebugDrawBox_800590EC(&position, effect->field20, effect->field22);
    }
}
