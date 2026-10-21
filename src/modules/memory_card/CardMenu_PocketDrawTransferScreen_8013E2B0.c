#include "ctx.h"

extern s16 D_8013AF7E_state;

extern void CardMenu_PocketDrawIcons_8013E458(void);
extern void CardMenu_PocketDrawCounts_8013E628(void);
extern void CardMenu_PocketDrawButtonIcons_8013EC08(void);
extern void CardMenu_PocketDrawButtonLabels_8013FED0(void);
extern void CardMenu_DrawWindow_80136160(s32, s32, s32, s32);
extern void CardMenu_DrawBackground_80139A80(void);

s32 CardMenu_PocketDrawTransferScreen_8013E2B0(void) {
    CardMenu_PocketDrawIcons_8013E458();
    CardMenu_PocketDrawCounts_8013E628();

    if (D_8013AF7E_state == 0x1D) {
        CardMenu_PocketDrawButtonIcons_8013EC08();
        CardMenu_PocketDrawButtonLabels_8013FED0();
    }

    CardMenu_DrawWindow_80136160(0xC, 0x14, 0x160, 0x5E);
    CardMenu_DrawWindow_80136160(0xC, 0x7E, 0x160, 0x6A);
    CardMenu_DrawBackground_80139A80();
    return 0;
}
