#include "ctx.h"
extern s32 D_80137830_subState;
extern s32 Title_Menu_80136D00(void);
extern void Title_DebugOptionMenu_80136F6C(void);
// Dispatches on D_80137830_subState: 0 = the LOAD/NEW menu, 4 = the debug
// option menu, 1/2/5/6/8/9 return exit codes -3/-6/-4/-5/-8/-10 to Title_Main,
// 3 and 7 do nothing.
s32 Title_Update_80136C5C(void) {
    switch (D_80137830_subState) {
    case 0:
        if (Title_Menu_80136D00() < 0) return -1;
        break;
    case 1: return -3;
    case 2: return -6;
    case 4: Title_DebugOptionMenu_80136F6C(); return 0;
    case 5: return -4;
    case 6: return -5;
    case 8: return -8;
    case 9: return -10;
    case 3:
    case 7: break;
    }

    return 0;
}
