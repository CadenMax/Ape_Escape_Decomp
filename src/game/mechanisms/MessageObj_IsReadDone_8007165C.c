#include "ctx.h"

extern u8 D_800BBE59_messageReadState;
extern s32 MessageWindow_IsOpen_8008E01C(void);

// Returns 1 when the message playback state D_800BBE59_messageReadState is 2 (text shown) and MessageWindow_IsOpen() is 0.
s32 MessageObj_IsReadDone_8007165C(void) {
    s32 temp;

    if (D_800BBE59_messageReadState == 2) {
        temp = MessageWindow_IsOpen_8008E01C();
        if (temp == 0) {
            return 1;
        }
    }

    return 0;
}
