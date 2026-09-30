#include "ctx.h"

typedef struct {
    u8 pad[0xE8];
    u8 unkE8;
    u8 pad2[0xF0 - 0xE9];
} Pad;

extern s32 D_80118C4C;
extern Pad *D_80118C34_padPorts;
extern void func_8011263C(void);

void PadStopCom_80111DD4(void) {
    func_8011263C();
}

s32 func_80111DF4(s32 arg0) {
    if (D_80118C4C != 0) {
        return D_80118C34_padPorts[arg0 >> 4].unkE8 == 8;
    }
    return 0;
}
