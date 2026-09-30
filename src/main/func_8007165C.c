#include "ctx.h"

extern u8 D_800BBE59;
extern s32 MsgWin_IsOpen_8008E01C(void);

// Returns 1 when D_800BBE59 == 2 and func_8008E01C() (D_800F5AC0) is 0, i.e. the playback started by func_80071814 has finished.
s32 func_8007165C(void) {
    s32 temp;

    if (D_800BBE59 == 2) {
        temp = MsgWin_IsOpen_8008E01C();
        if (temp == 0) {
            return 1;
        }
    }
    return 0;
}
