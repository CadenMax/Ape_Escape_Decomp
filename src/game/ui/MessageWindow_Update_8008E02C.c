#include "ctx.h"

extern u8 D_800F5AC0_messageWindow;
extern void MessageWindow_Step_8008E0DC(void);
extern void MessageWindow_DrawFrame_8008E31C(void);

void MessageWindow_Update_8008E02C(void) {
    if (D_800F5AC0_messageWindow != 0) {
        MessageWindow_Step_8008E0DC();
        MessageWindow_DrawFrame_8008E31C();
    }
}
