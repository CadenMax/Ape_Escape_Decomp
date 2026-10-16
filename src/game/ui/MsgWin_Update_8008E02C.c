#include "ctx.h"

extern u8 D_800F5AC0_msgWin;
extern void MsgWin_Step_8008E0DC(void);
extern void MsgWin_DrawFrame_8008E31C(void);

void MsgWin_Update_8008E02C(void) {
    if (D_800F5AC0_msgWin != 0) {
        MsgWin_Step_8008E0DC();
        MsgWin_DrawFrame_8008E31C();
    }
}
