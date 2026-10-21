#include "ctx.h"
#include "zako.h"

extern s32 ZakoAI_Type6B_PlayerDistance_8013F2A4(Zako *arg0);
extern void ZakoAI_Type6B_SetAnim_8013F1F4(Zako *arg0, s32 arg1);

s32 ZakoAI_Type6B_ChooseAttack_8013F318(Zako *z) {
    if (ZakoAI_Type6B_PlayerDistance_8013F2A4(z) == -1) {
        return 0;
    }

    if (z->unk8F != 0) {
        z->state = 6;
        ZakoAI_Type6B_SetAnim_8013F1F4(z, 9);
    } else {
        z->state = 9;
        ZakoAI_Type6B_SetAnim_8013F1F4(z, 8);
    }

    z->unk8F ^= 1;
    return 1;
}
