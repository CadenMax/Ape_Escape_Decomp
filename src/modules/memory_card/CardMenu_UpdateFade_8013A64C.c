#include "ctx.h"

extern s16 D_8013AF8E_fadeState;
extern s16 D_8013AF90_fadeLevel;
extern void CardMenu_DrawFade_8013A724(void);

s32 CardMenu_UpdateFade_8013A64C(void) {
    s16 temp;

    switch (D_8013AF8E_fadeState) {
    case 0:
        CardMenu_DrawFade_8013A724();
        temp = D_8013AF90_fadeLevel - 1;
        D_8013AF90_fadeLevel = temp;

        if (temp < 0) {
            D_8013AF8E_fadeState = 1;
            D_8013AF90_fadeLevel = 0;
        }

        return 0;
    case 1:
        return 0;
    case 2:
        CardMenu_DrawFade_8013A724();
        temp = D_8013AF90_fadeLevel + 1;
        D_8013AF90_fadeLevel = temp;

        if (temp >= 0x1F) {
            D_8013AF8E_fadeState = 1;
            D_8013AF90_fadeLevel = 0;
            return -1;
        }

        return 0;
    }

    return 0;
}
