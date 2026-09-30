#include "ctx.h"
#include "zako.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern Vec3s D_80145D30;

void ZakoAI_Type1E_SetStrikeCentre_80140530(Zako *e) {
    D_80145D30.x = e->posX;
    D_80145D30.y = e->posY;
    D_80145D30.z = e->posZ;
}
