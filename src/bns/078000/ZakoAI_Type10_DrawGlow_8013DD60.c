#include "ctx.h"
#include "zako.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern void Effect_DrawGlow_8006AC50(Vec3s *, s32, s32);

void ZakoAI_Type10_DrawGlow_8013DD60(Zako *arg0) {
    Vec3s sp10;
    Vec3s *temp;

    temp = (Vec3s *)arg0->attach0;
    sp10.x = temp->x;
    sp10.y = temp->y + 0xDC;
    sp10.z = temp->z;
    Effect_DrawGlow_8006AC50(&sp10, 2, 1);
}
