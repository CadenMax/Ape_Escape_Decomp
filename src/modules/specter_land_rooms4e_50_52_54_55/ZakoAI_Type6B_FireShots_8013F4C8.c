#include "ctx.h"
#include "zako.h"

typedef struct {
    u16 a, b;
} Key;

extern void VectorNormalSS(SVECTOR *, SVECTOR *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void EnemyShot_Spawn_80059324(s16 *, Zako *, s32, SVECTOR *);
void ZakoAI_Type6B_FireShots_8013F4C8(Zako *obj) {
    SVECTOR v;
    s16 *a;
    s16 *b;
    s32 t;

    t = obj->animFrame - ((Key *)obj->animTable)[obj->anim].a;
    if (t >= 5 && t < 31) {
        t = (t - 5) % 5;
        if (t == 0) {
            a = (s16 *)obj->attach0;
            b = (s16 *)obj->attach1;
            v.vx = a[0] - b[0];
            v.vy = 0;
            v.vz = a[2] - b[2];
            VectorNormalSS(&v, &v);
            v.vx /= 48;
            v.vy /= 48;
            v.vz /= 48;
            Obj_PlaySE_80055424(obj, 0x58);
            EnemyShot_Spawn_80059324(a, obj, 1, &v);
        } else if (t == 2) {
            Obj_PlaySE_80055424(obj, 0x58);
        }
    }
}
