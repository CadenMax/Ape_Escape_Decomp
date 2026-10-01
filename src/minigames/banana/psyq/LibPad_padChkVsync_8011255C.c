#include "ctx.h"

extern s32 D_80118C68_padVsyncFlag;

// Psy-Q LIBPAD _padChkVsync (main 0x8002C2FC, same slot just before _padStartCom): returns and clears the VSync flag.
s32 LibPad_padChkVsync_8011255C(void) {
    s32 flag;

    flag = D_80118C68_padVsyncFlag;
    D_80118C68_padVsyncFlag = 0;
    return flag;
}
