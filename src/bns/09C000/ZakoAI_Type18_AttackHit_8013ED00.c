#include "ctx.h"
#include "zako.h"

typedef struct SubEntry {
    u16 unk0;
    u16 unk2;
} SubEntry;

extern void Obj_PlaySE_80055424(Zako *, s32);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern s32 Zako_AddHitSphere_8005815C(s32, s32, s16, s16, s32, s32, s32);

void ZakoAI_Type18_AttackHit_8013ED00(Zako *arg0, s32 arg1) {
    s32 temp;

    temp = arg0->animFrame - ((SubEntry *)arg0->animTable)[arg0->anim].unk0;
    if (temp == 0x2A) {
        Obj_PlaySE_80055424(arg0, 0x1A);
    }
    if (!(arg0->flags.w & 1) && (temp >= 0x30) && (temp < 0x36)) {
        if (Zako_PopHitResult_8005830C(arg0, 0) == 6) {
            arg0->flags.w |= 1;
            return;
        }
        arg0->hit[0] = Zako_AddHitSphere_8005815C(arg1, 0x12C,
            (s16) (arg0->posX + ((arg0->dir.vx * 25) >> 9)),
            (s16) (arg0->posY - 0xC8),
            (s16) (arg0->posZ + ((arg0->dir.vz * 25) >> 9)), 1, 0x203);
    }
}
