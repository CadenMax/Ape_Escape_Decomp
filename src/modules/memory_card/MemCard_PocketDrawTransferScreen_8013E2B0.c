#include "ctx.h"

extern s16 D_8013AF7E_state;

extern void MemCard_PocketDrawIcons_8013E458(void);
extern void MemCard_PocketDrawCounts_8013E628(void);
extern void MemCard_PocketDrawButtonIcons_8013EC08(void);
extern void MemCard_PocketDrawButtonLabels_8013FED0(void);
extern void MemCard_DrawWindow_80136160(s32, s32, s32, s32);
extern void MemCard_DrawBackground_80139A80(void);

s32 MemCard_PocketDrawTransferScreen_8013E2B0(void) {
    MemCard_PocketDrawIcons_8013E458();
    MemCard_PocketDrawCounts_8013E628();
    if (D_8013AF7E_state == 0x1D) {
        MemCard_PocketDrawButtonIcons_8013EC08();
        MemCard_PocketDrawButtonLabels_8013FED0();
    }
    MemCard_DrawWindow_80136160(0xC, 0x14, 0x160, 0x5E);
    MemCard_DrawWindow_80136160(0xC, 0x7E, 0x160, 0x6A);
    MemCard_DrawBackground_80139A80();
    return 0;
}
