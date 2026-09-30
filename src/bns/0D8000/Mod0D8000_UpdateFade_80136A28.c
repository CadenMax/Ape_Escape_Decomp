#include "ctx.h"

extern s16 D_80136CF2;
extern s16 D_80136CF4;
extern void Mod0D8000_DrawFade_80136B00(void);

s32 Mod0D8000_UpdateFade_80136A28(void) {
    switch (D_80136CF2) {
    case 0:
        Mod0D8000_DrawFade_80136B00();
        D_80136CF4--;
        if (D_80136CF4 < 0) {
            D_80136CF2 = 1;
            D_80136CF4 = 0;
        }
        break;
    case 1:
        break;
    case 2:
        Mod0D8000_DrawFade_80136B00();
        D_80136CF4++;
        if (D_80136CF4 >= 0x1F) {
            D_80136CF2 = 1;
            D_80136CF4 = 0;
            return -1;
        }
        break;
    }
    return 0;
}
