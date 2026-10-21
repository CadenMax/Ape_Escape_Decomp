#include "ctx.h"
#include "pad.h"

extern Pad D_800E53E0_pad;
extern PadRecv D_800E5390_padBufs[2];
extern s32 D_800A8B38_demoPlaying;

void Pad_ReadSticks_8001300C(void) {
    u32 idx;
    u8 *p;

    idx = (D_800E53E0_pad.head + 1) % 40;
    p = D_800E53E0_pad.samples[idx].ub;

    if (D_800A8B38_demoPlaying == 0) {
        if (D_800E5390_padBufs[0].id != 0x73) {
            D_800E5390_padBufs[0].rx = 0x80;
            D_800E5390_padBufs[0].ry = 0x80;
            D_800E5390_padBufs[0].lx = 0x80;
            D_800E5390_padBufs[0].ly = 0x80;
        }

        p[0] = D_800E5390_padBufs[0].rx + 0x80;
        p[1] = 0x7F - D_800E5390_padBufs[0].ry;
        p[2] = D_800E5390_padBufs[0].lx + 0x80;
        p[3] = 0x7F - D_800E5390_padBufs[0].ly;
        D_800E53E0_pad.rightGesture[idx] = 0;
        D_800E53E0_pad.head = idx;
    }
}
