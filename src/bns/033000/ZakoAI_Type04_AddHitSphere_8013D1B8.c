#include "ctx.h"
#include "zako.h"

typedef struct Unk74 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Unk74;

extern s32 Zako_AddHitSphere_8005815C(Zako *self, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);

void ZakoAI_Type04_AddHitSphere_8013D1B8(Zako *z) {
    Unk74 *att;

    att = (Unk74 *)z->attach0;
    z->hit[0] = Zako_AddHitSphere_8005815C(z, 0x12C, att->unk0, att->unk2, att->unk4, 1, 0x202);
}
