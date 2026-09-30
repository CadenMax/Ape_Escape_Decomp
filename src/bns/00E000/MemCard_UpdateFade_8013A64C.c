#include "ctx.h"

extern s16 D_8013AF8E;
extern s16 D_8013AF90;
extern void MemCard_DrawFade_8013A724(void);

s32 MemCard_UpdateFade_8013A64C(void) {
    s16 temp;

    switch (D_8013AF8E) {
    case 0:
        MemCard_DrawFade_8013A724();
        temp = D_8013AF90 - 1;
        D_8013AF90 = temp;
        if (temp < 0) {
            D_8013AF8E = 1;
            D_8013AF90 = 0;
        }
        return 0;
    case 1:
        return 0;
    case 2:
        MemCard_DrawFade_8013A724();
        temp = D_8013AF90 + 1;
        D_8013AF90 = temp;
        if (temp >= 0x1F) {
            D_8013AF8E = 1;
            D_8013AF90 = 0;
            return -1;
        }
        return 0;
    }
    return 0;
}
