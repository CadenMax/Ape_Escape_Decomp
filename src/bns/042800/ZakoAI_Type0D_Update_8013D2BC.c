#include "ctx.h"
#include "zako.h"

typedef struct Anim88 {
    u16 unk0;
    u16 unk2;
} Anim88;


extern void func_80058154(Zako *, s16);
extern void ZakoAI_Type0D_AimAtPlayer_8013D254(Zako *);
extern void ZakoAI_Type0D_StartAttack_8013D200(Zako *);
extern void ZakoAI_Type0D_FireShot_8013D0D0(Zako *);
extern void ZakoAI_Type0D_MoveShot_8013D000(Zako *);
extern void Zako_PlayCycleSE_80054240(Zako *);

void ZakoAI_Type0D_Update_8013D2BC(Zako *arg0) {
    s32 temp_s1;
    s32 temp_a0;
    s32 temp_v0;
    s16 temp;

    if (!arg0->flags.bits.init) {
        arg0->shadowSize = 0x32;
        arg0->turnSpeed = 0x5B;
        arg0->radius = 0x3C;
        arg0->attack = 0x201;
        arg0->collFlags = -0x7DFE;
        arg0->viewRadius = 0x64;
        arg0->hitAnim = 3;
        arg0->drops = 5;
        arg0->countdown = 0;
        arg0->anim = 0;
        temp = arg0->homeY - 0xC8;
        arg0->homeY = temp;
        arg0->posY = temp;
        arg0->flags.bits.rotMode = 2;
        arg0->animFrame = arg0->animTable[0];
        arg0->flags.bits.init = 1;
    }
    func_80058154(arg0, arg0->radius);
    ZakoAI_Type0D_AimAtPlayer_8013D254(arg0);
    temp_s1 = arg0->state;
    switch (temp_s1) {
    case 1:
        if (arg0->countdown == 0) {
            ZakoAI_Type0D_StartAttack_8013D200(arg0);
        }
        if (arg0->animFrame >= ((Anim88 *)arg0->animTable)[arg0->anim].unk2) {
            temp_v0 = arg0->countdown;
            if (temp_v0 != 0) {
                arg0->countdown = temp_v0 - 1;
            }
        }
        break;
    case 2:
        ZakoAI_Type0D_FireShot_8013D0D0(arg0);
        temp_a0 = arg0->anim;
        if (arg0->animFrame >= ((Anim88 *)arg0->animTable)[temp_a0].unk2) {
            if (temp_a0 == temp_s1) {
                arg0->state = 1;
                arg0->anim = 0;
                arg0->animFrame = arg0->animTable[0];
                arg0->countdown = 5;
            } else {
                arg0->anim = temp_s1;
                arg0->animFrame = ((Anim88 *)arg0->animTable)[2].unk0;
            }
        }
        break;
    }
    ZakoAI_Type0D_MoveShot_8013D000(arg0);
    Zako_PlayCycleSE_80054240(arg0);
}
