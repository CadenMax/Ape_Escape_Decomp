#include "ctx.h"
#include "zako.h"

typedef struct Unk88 {
    char pad0[8];
    u16 unk8;
} Unk88;

extern void Obj_Countdown_800558AC(Zako *arg0, s32 arg1);

void ZakoAI_Type6C_StartShoot_8013EB00(Zako *arg0) {
    arg0->state = 4;
    arg0->anim = 2;
    arg0->animFrame = ((Unk88 *)arg0->animTable)->unk8;
    Obj_Countdown_800558AC(arg0, 0x3C);
}
