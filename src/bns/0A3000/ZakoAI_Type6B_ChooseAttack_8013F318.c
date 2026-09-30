#include "ctx.h"
#include "zako.h"

extern s32 ZakoAI_Type6B_PlayerDistance_8013F2A4(Zako *arg0);
extern void ZakoAI_Type6B_SetAnim_8013F1F4(Zako *arg0, s32 arg1);

s32 ZakoAI_Type6B_ChooseAttack_8013F318(Zako *arg0) {
    if (ZakoAI_Type6B_PlayerDistance_8013F2A4(arg0) == -1) {
        return 0;
    }
    if (arg0->unk8F != 0) {
        arg0->state = 6;
        ZakoAI_Type6B_SetAnim_8013F1F4(arg0, 9);
    } else {
        arg0->state = 9;
        ZakoAI_Type6B_SetAnim_8013F1F4(arg0, 8);
    }
    arg0->unk8F ^= 1;
    return 1;
}
