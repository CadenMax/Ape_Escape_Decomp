#include "ctx.h"
#include "pad.h"


extern Pad D_800E53E0_pad;
extern s16 D_8013AF82_yesNoCursor;
extern s16 D_8013AF8E_fadeState;

extern void CardMenu_DrawYesNo_8014001C(s16);
extern void Sound_PlaySE_800878D0(s32);
extern s32 CardMenu_ConfirmPressed_8013A418(void);

s32 CardMenu_YesNoInput_80139F20(void) {
    s32 ret;

    CardMenu_DrawYesNo_8014001C(D_8013AF82_yesNoCursor);

    if (D_8013AF8E_fadeState != 1) {
        ret = 0;
    } else {
        if (D_800E53E0_pad.repeat == 0x1000) {
            Sound_PlaySE_800878D0(0);
            D_8013AF82_yesNoCursor = D_8013AF82_yesNoCursor == 0;
        }

        if (D_800E53E0_pad.repeat == 0x4000) {
            Sound_PlaySE_800878D0(0);
            D_8013AF82_yesNoCursor = D_8013AF82_yesNoCursor == 0;
        }

        if (CardMenu_ConfirmPressed_8013A418() == 0) {
            ret = 0;
        } else {
            Sound_PlaySE_800878D0(3);
            ret = D_8013AF82_yesNoCursor + 1;
        }
    }

    return ret;
}
