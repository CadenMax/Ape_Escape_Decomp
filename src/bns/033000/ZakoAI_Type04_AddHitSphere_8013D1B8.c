#include "ctx.h"
#include "zako.h"

typedef struct Unk74 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Unk74;

extern s32 Zako_AddHitSphere_8005815C(Zako *self, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);

void ZakoAI_Type04_AddHitSphere_8013D1B8(Zako *arg0) {
    Unk74 *p;

    p = (Unk74 *)arg0->attach0;
    arg0->hit[0] = Zako_AddHitSphere_8005815C(arg0, 0x12C, p->unk0, p->unk2, p->unk4, 1, 0x202);
}
