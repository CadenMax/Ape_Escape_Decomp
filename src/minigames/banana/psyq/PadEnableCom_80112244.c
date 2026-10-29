#include "ctx.h"
#include "mini3_libpad.h"

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
extern s32 D_8011CAF4_padRestPeriod1[];

s32 PadEnableCom_80112244(s32 mode) {
    u32 cur;
    s32 hi;
    s32 lo;

    hi = D_80118C54_padChanStop << 1;
    lo = D_80118C50_padChanStart == 0;
    cur = hi | lo;
    if (cur == mode) {
        return cur;
    }

    D_80118C38_padIntExec = 0;

    if (mode & 1) {
        D_80118C50_padChanStart = 0;

        if (D_8011CAF0_padRestPeriod[0] >= 0x96) {
            D_80118C04_padFuncClrInfo(D_80118C34_padPorts);
        }

        D_8011CAF0_padRestPeriod[0] = 0;
    } else {
        D_80118C50_padChanStart = 1;
    }

    if (mode & 2) {
        D_80118C54_padChanStop = 1;

        if (D_8011CAF4_padRestPeriod1[0] >= 0x96) {
            D_80118C04_padFuncClrInfo(D_80118C34_padPorts + 1);
        }

        D_8011CAF4_padRestPeriod1[0] = 0;
    } else {
        D_80118C54_padChanStop = 0;
    }

    D_80118C38_padIntExec = 1;
    return cur;
}
