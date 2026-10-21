#include "ctx.h"

typedef struct {
    u8 pad[0xE8];
    u8 curId;                           // current terminal ID (InfoModeCurID)
    u8 pad2[0xF0 - 0xE9];
} Pad;

extern s32 D_80118C4C_padModeMtap;
extern Pad *D_80118C34_padPorts;
extern void LibPad_padStopCom_8011263C(void);

void PadStopCom_80111DD4(void) {
    LibPad_padStopCom_8011263C();
}

// libpad PadChkMtap
s32 func_80111DF4(s32 port) {
    if (D_80118C4C_padModeMtap != 0) {
        return D_80118C34_padPorts[port >> 4].curId == 8;
    }

    return 0;
}
