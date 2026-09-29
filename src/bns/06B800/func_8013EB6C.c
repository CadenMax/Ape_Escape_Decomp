#include "ctx.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct Actor {
    u8 unk00[0x74];
    Vec3s *unk74;
} Actor;

extern u16 D_800AE9D0;
extern s32 func_8002FC40(s32 angle);
extern s32 func_8002FB70(s32 angle);
extern void Effect_Spawn_80069918(s32 arg0, Vec3s *arg1);

void func_8013EB6C(Actor *arg0) {
    Vec3s pos;
    Vec3s *base;
    s32 i;
    s32 angle;
    s32 radius;

    base = arg0->unk74;
    i = 8;
    do {
        D_800AE9D0 = (D_800AE9D0 * 5) + 1;
        angle = ((D_800AE9D0 >> 8) << 12) / 255;
        D_800AE9D0 = (D_800AE9D0 * 5) + 1;
        radius = (D_800AE9D0 >> 10) + 180;
        pos.x = base->x + ((func_8002FC40(angle) * radius) >> 12);
        D_800AE9D0 = (D_800AE9D0 * 5) + 1;
        pos.y = base->y - ((D_800AE9D0 >> 8) * 7);
        pos.z = base->z + ((func_8002FB70(angle) * radius) >> 12);
        i--;
        Effect_Spawn_80069918(0x2B, &pos);
    } while (i > 0);
}
