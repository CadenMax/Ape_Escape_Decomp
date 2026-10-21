#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct Obj88 {
    char pad0[0x18];
    u16 start6;                         // animTable[6].start (set with anim 6 on a hit)
    char pad1A[0x20 - 0x1A];
    u16 start8;                         // animTable[8].start (set with anim 8 on the hit branch that turns it toward Spike, SE 0x67)
} Obj88;

extern Player D_800EC2A0_player;
extern s32 Zako_SeesPlayer_800567D8(Zako *, s32, s32, s32);
extern void Zako_DisableCollision_80051E54(Zako *);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_PlayHitEffect_80052884(Zako *);
extern void ZakoAI_Type3C_TakeHit_8013E1D0(Zako *);

void ZakoAI_Type3C_CheckHit_8013E1F4(Zako *z, s32 swinging) {
    u32 contact;

    contact = z->contact >> 0x1C;
    if (contact == 0xB) {
        if ((Zako_SeesPlayer_800567D8(z, 0xB4, 0, 0) != 0) && (swinging == 0)) {
            z->state = contact;
            z->anim = 8;
            z->animFrame = ((Obj88 *)z->animTable)->start8;
            Zako_DisableCollision_80051E54(z);
            Obj_TurnToward_8005687C(z, D_800EC2A0_player.posX - z->posX, D_800EC2A0_player.posZ - z->posZ, 0, 0x1000);
            Obj_PlaySE_80055424(z, 0x67);
            z->flags.w = z->flags.w & ~1;
            return;
        }

        Zako_PlayHitEffect_80052884(z);
        z->state = 5;
        z->anim = 6;
        z->animFrame = ((Obj88 *)z->animTable)->start6;
        ZakoAI_Type3C_TakeHit_8013E1D0(z);
    }
}
