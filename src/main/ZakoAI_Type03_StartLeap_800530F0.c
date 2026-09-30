#include "ctx.h"
#include "zako.h"

extern void Zako_LeapAtPlayer_800571E4(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_SpawnEffect_80057524(Zako *, s32, s32, s32, s32);

// ZakoAI type 0x03: enter state 11 (anim 4, leap at player, SE 0x68, smaller hit size)
void ZakoAI_Type03_StartLeap_800530F0(Zako *arg0) {
    arg0->state = 0xB;
    arg0->anim = 4;
    arg0->animFrame = arg0->animTable[8];
    Zako_LeapAtPlayer_800571E4(arg0);
    Obj_PlaySE_80055424(arg0, 0x68);
    arg0->flags.w &= ~1;
    Zako_SpawnEffect_80057524(arg0, 4, 0, 0, 0);
    arg0->radius = 0x2D;
    arg0->viewRadius = 0x72;
}
