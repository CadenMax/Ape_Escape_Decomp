#include "ctx.h"

extern s16 D_80136CF2_fadeState;
extern s16 D_80136CF4_fadeLevel;
extern void Mod0D8000_DrawFade_80136B00(void);

s32 Mod0D8000_UpdateFade_80136A28(void) {
    switch (D_80136CF2_fadeState) {
    case 0:
        Mod0D8000_DrawFade_80136B00();
        D_80136CF4_fadeLevel--;
        if (D_80136CF4_fadeLevel < 0) {
            D_80136CF2_fadeState = 1;
            D_80136CF4_fadeLevel = 0;
        }
        break;
    case 1:
        break;
    case 2:
        Mod0D8000_DrawFade_80136B00();
        D_80136CF4_fadeLevel++;
        if (D_80136CF4_fadeLevel >= 0x1F) {
            D_80136CF2_fadeState = 1;
            D_80136CF4_fadeLevel = 0;
            return -1;
        }
        break;
    }
    return 0;
}
