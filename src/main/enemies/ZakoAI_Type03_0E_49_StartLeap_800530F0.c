#include "ctx.h"
#include "zako.h"

extern void Zako_LeapAtPlayer_800571E4(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_SpawnEffect_80057524(Zako *, s32, s32, s32, s32);

// ZakoAI types 0x03/0x0E/0x49 handler, in practice type 0x49 (only caller: state 10, which EndKnockback sets for type 0x49 only): enter state 11 (anim 4, leap at player, SE 0x68, smaller hit size)
void ZakoAI_Type03_0E_49_StartLeap_800530F0(Zako *z) {
    z->state = 0xB;
    z->anim = 4;
    z->animFrame = z->animTable[8];
    Zako_LeapAtPlayer_800571E4(z);
    Obj_PlaySE_80055424(z, 0x68);
    z->flags.w &= ~1;
    Zako_SpawnEffect_80057524(z, 4, 0, 0, 0);
    z->radius = 0x2D;
    z->height = 0x72;
}
