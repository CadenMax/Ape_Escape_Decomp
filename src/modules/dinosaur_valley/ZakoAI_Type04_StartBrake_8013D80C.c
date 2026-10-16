#include "ctx.h"
#include "zako.h"

typedef struct Sub {
    char pad0[0x20];
    u16 anim8Start;                     // animTable[8].start
} Sub;

extern void Zako_ShakeCamera_800553EC(Zako *, s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Obj_Countdown_800558AC(Zako *, s32);

void ZakoAI_Type04_StartBrake_8013D80C(Zako *p) {
    s32 n;
    s32 temp;
    s32 v94;

    n = 1;
    p->state = 4;
    p->anim = 8;
    temp = ((Sub *)p->animTable)->anim8Start;
    v94 = p->velX / 2;
    p->velX = v94;
    p->velZ = p->velZ / 2;
    p->animFrame = temp;
    Zako_ShakeCamera_800553EC(p, n, v94, temp);
    Obj_PlaySE_80055424(p, 0x98);
    Obj_PlaySE_80055424(p, 0xB4);
    Obj_Countdown_800558AC(p, 0x1F);
}
