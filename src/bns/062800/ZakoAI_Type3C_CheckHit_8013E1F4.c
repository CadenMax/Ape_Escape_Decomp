#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct Obj88 {
    char pad0[0x18];
    u16 unk18;
    char pad1A[0x20 - 0x1A];
    u16 unk20;
} Obj88;

extern Player D_800EC2A0_player;
extern s32 Zako_SeesPlayer_800567D8(Zako *, s32, s32, s32);
extern void Zako_DisableCollision_80051E54(Zako *);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_PlayHitFX_80052884(Zako *);
extern void ZakoAI_Type3C_TakeHit_8013E1D0(Zako *);

void ZakoAI_Type3C_CheckHit_8013E1F4(Zako *arg0, s32 arg1) {
    u32 temp_s1;

    temp_s1 = arg0->contact >> 0x1C;
    if (temp_s1 == 0xB) {
        if ((Zako_SeesPlayer_800567D8(arg0, 0xB4, 0, 0) != 0) && (arg1 == 0)) {
            arg0->state = temp_s1;
            arg0->anim = 8;
            arg0->animFrame = ((Obj88 *)arg0->animTable)->unk20;
            Zako_DisableCollision_80051E54(arg0);
            Obj_TurnToward_8005687C(arg0, D_800EC2A0_player.posX - arg0->posX, D_800EC2A0_player.posZ - arg0->posZ, 0, 0x1000);
            Obj_PlaySE_80055424(arg0, 0x67);
            arg0->flags.w = arg0->flags.w & ~1;
            return;
        }
        Zako_PlayHitFX_80052884(arg0);
        arg0->state = 5;
        arg0->anim = 6;
        arg0->animFrame = ((Obj88 *)arg0->animTable)->unk18;
        ZakoAI_Type3C_TakeHit_8013E1D0(arg0);
    }
}
