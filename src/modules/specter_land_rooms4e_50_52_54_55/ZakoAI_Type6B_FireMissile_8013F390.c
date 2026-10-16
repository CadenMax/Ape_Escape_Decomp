#include "ctx.h"
#include "zako.h"

typedef struct {
    u16 a, b;
} Key;

extern u16 D_800AE9D0_rand1;
extern s32 EnemyShot_Spawn_80059324(SVECTOR *, Zako *, s32, s32);
void ZakoAI_Type6B_FireMissile_8013F390(Zako *obj, s32 k, s32 frame) {
    SVECTOR v;
    s16 *a;
    s16 *b;
    s32 w;
    s32 dy;
    u16 t;

    frame++;
    if (obj->animFrame == ((Key *)obj->animTable)[obj->anim].a + frame) {
        a = (s16 *)obj->attach0;
        b = (s16 *)obj->attach1;
        w = -(k * 2) + 12;
        dy = (k & 1) * 14 + 10;
        v.vx = (a[0] * w + b[0] * (16 - w)) / 16;
        v.vy = a[1] + dy;
        v.vz = (a[2] * w + b[2] * (16 - w)) / 16;
        t = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D0_rand1 = t;
        EnemyShot_Spawn_80059324(&v, obj, 6, (u16)((t >> 8) % 5));
    }
}
