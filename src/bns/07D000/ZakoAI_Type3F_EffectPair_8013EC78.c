#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

extern void ZakoAI_Type3F_LocalToWorld_8013EBF4(void *, Vec3s16 *);
extern void Effect_Spawn_80069918(void *, Vec3s16 *);

void ZakoAI_Type3F_EffectPair_8013EC78(void *arg0, s16 x, s16 y, s16 z, void *arg4) {
    Vec3s16 v;

    v.x = x;
    v.y = y;
    v.z = z;
    ZakoAI_Type3F_LocalToWorld_8013EBF4(arg0, &v);
    Effect_Spawn_80069918(arg4, &v);
    v.x = -x;
    v.y = y;
    v.z = z;
    ZakoAI_Type3F_LocalToWorld_8013EBF4(arg0, &v);
    Effect_Spawn_80069918(arg4, &v);
}
