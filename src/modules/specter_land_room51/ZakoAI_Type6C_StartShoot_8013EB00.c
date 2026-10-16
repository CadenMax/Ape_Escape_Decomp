#include "ctx.h"
#include "zako.h"

typedef struct Unk88 {
    char pad0[8];
    u16 anim2Start;                     // animTable[2].start
} Unk88;

extern void Obj_Countdown_800558AC(Zako *arg0, s32 arg1);

void ZakoAI_Type6C_StartShoot_8013EB00(Zako *z) {
    z->state = 4;
    z->anim = 2;
    z->animFrame = ((Unk88 *)z->animTable)->anim2Start;
    Obj_Countdown_800558AC(z, 0x3C);
}
