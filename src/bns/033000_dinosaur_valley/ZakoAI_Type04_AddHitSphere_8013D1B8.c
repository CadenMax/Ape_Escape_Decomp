#include "ctx.h"
#include "zako.h"

typedef struct Unk74 {
    s16 x;                              // attach point x
    s16 y;                              // attach point y
    s16 z;                              // attach point z
} Unk74;

extern s32 Zako_AddHitSphere_8005815C(Zako *self, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);

void ZakoAI_Type04_AddHitSphere_8013D1B8(Zako *z) {
    Unk74 *att;

    att = (Unk74 *)z->attach0;
    z->hit[0] = Zako_AddHitSphere_8005815C(z, 0x12C, att->x, att->y, att->z, 1, 0x202);
}
