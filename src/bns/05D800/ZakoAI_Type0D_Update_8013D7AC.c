#include "ctx.h"
#include "zako.h"

typedef struct AnimEntry {
    u16 unk0;
    u16 unk2;
} AnimEntry;


extern void func_80058154(Zako *, s16);
extern void ZakoAI_Type0D_AimAtPlayer_8013D744(Zako *);
extern void ZakoAI_Type0D_StartAttack_8013D6F0(Zako *);
extern void ZakoAI_Type0D_FireShot_8013D5C0(Zako *);
extern void ZakoAI_Type0D_MoveShot_8013D4F0(Zako *);
extern void Zako_PlayCycleSE_80054240(Zako *);

void ZakoAI_Type0D_Update_8013D7AC(Zako *arg0) {
    u16 temp;
    int state;
    int frame;

    if (arg0->flags.bits.init == 0) {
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
        arg0->posY = (s16) temp;
        arg0->flags.bits.rotMode = 2;
        arg0->animFrame = ((AnimEntry *)arg0->animTable)[0].unk0;
        arg0->flags.bits.init = 1;
    }
    func_80058154(arg0, arg0->radius);
    ZakoAI_Type0D_AimAtPlayer_8013D744(arg0);
    state = arg0->state;
    switch (state) {
    case 1:
        if (arg0->countdown == 0) {
            ZakoAI_Type0D_StartAttack_8013D6F0(arg0);
        }
        if (arg0->animFrame >= ((AnimEntry *)arg0->animTable)[arg0->anim].unk2) {
            if (arg0->countdown != 0) {
                arg0->countdown = arg0->countdown - 1;
            }
        }
        break;
    case 2:
        ZakoAI_Type0D_FireShot_8013D5C0(arg0);
        frame = arg0->anim;
        if (arg0->animFrame >= ((AnimEntry *)arg0->animTable)[frame].unk2) {
            if (frame == state) {
                arg0->state = 1;
                arg0->anim = 0;
                arg0->animFrame = ((AnimEntry *)arg0->animTable)[0].unk0;
                arg0->countdown = 5;
            } else {
                arg0->anim = state;
                arg0->animFrame = ((AnimEntry *)arg0->animTable)[2].unk0;
            }
        }
        break;
    }
    ZakoAI_Type0D_MoveShot_8013D4F0(arg0);
    Zako_PlayCycleSE_80054240(arg0);
}
