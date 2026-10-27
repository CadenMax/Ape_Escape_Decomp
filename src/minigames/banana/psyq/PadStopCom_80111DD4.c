#include "ctx.h"
#include "mini3_libpad.h"

void PadStopCom_80111DD4(void) {
    LibPad_padStopCom_8011263C();
}

// libpad PadChkMtap
s32 PadChkMtap_80111DF4(s32 port) {
    if (D_80118C4C_padModeMtap != 0) {
        return D_80118C34_padPorts[port >> 4].curId == 8;
    }

    return 0;
}
