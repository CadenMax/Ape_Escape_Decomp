#include "ctx.h"
#include "zako.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern u16 D_800AE9D0_rand1;
extern s32 func_8002FC40(s32 angle);
extern s32 func_8002FB70(s32 angle);
extern void Effect_Spawn_80069918(s32 arg0, Vec3s *arg1);

void ZakoAI_Type2C_SinkEffects_8013EB6C(Zako *arg0) {
    Vec3s pos;
    Vec3s *base;
    s32 i;
    s32 angle;
    s32 radius;

    base = (Vec3s *)arg0->attach0;
    i = 8;
    do {
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        angle = ((D_800AE9D0_rand1 >> 8) << 12) / 255;
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        radius = (D_800AE9D0_rand1 >> 10) + 180;
        pos.x = base->x + ((func_8002FC40(angle) * radius) >> 12);
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        pos.y = base->y - ((D_800AE9D0_rand1 >> 8) * 7);
        pos.z = base->z + ((func_8002FB70(angle) * radius) >> 12);
        i--;
        Effect_Spawn_80069918(0x2B, &pos);
    } while (i > 0);
}
