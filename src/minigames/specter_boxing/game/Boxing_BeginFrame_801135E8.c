#include "ctx.h"
#include "minigame_pad.h"
#include "pad.h"
#include "libetc.h"
#include "libgpu.h"
#include "boxing.h"

// Data other files use too (declared in their headers), defined in the file that owns it.
s32 D_80135D20_padHeld = 0;
s32 D_80135D34_pad1Held = 0;
s32 D_80135D38_pad2Held = 0;
s32 D_80135D8C_padPressed = 0;
u32 *D_80135D90_curOt = 0;
u32 *D_80135D94_curOt2 = 0;
s32 D_80135DA4_pad1Pressed = 0;
s32 D_80135DA8_pad2Pressed = 0;

void Boxing_BeginFrame_801135E8(s16 useAnalog) {
    u32 b;
    u32 old;
    s32 v;

    D_80135E30_vsyncFlags |= 5;
    while (D_80135E30_vsyncFlags & 4) {
        VSync(0);
    }

    Boxing_PollPads_80113448();
    v = (D_80135D98_bufIdx ^ 1) & 1;
    D_80135D98_bufIdx = v;
    D_80135D90_curOt = D_801477A0_ots[v][0];
    D_80135D50_hudOt = D_801473D0_hudOts[v];
    D_80135D94_curOt2 = D_801477A0_ots[v][1];
    ClearOTag(D_80135D50_hudOt, 0x10);
    Boxing_ResetPrimBuffer_80104CD8();
    D_80135E30_vsyncFlags &= 0xFFFA;

    if (D_80135E2C_padState[0] == 2) {
        b = ~((D_8016A3A0_padBufs[0].btn[0] << 8) | D_8016A3A0_padBufs[0].btn[1]);
    } else {
        b = 0;
    }

    if (D_80135E2C_padState[0] == 2 && (*(s16 *)&D_8016A3A0_padBufs[0].status & 0xF0FF) == 0x7000) {
        if (useAnalog != 0) {
            if (D_8016A3A0_padBufs[0].lx < 0x20) {
                b |= 0x8000;
            }

            if (D_8016A3A0_padBufs[0].lx > 0xE0) {
                b |= 0x2000;
            }

            if (D_8016A3A0_padBufs[0].ly < 0x20) {
                b |= 0x1000;
            }

            if (D_8016A3A0_padBufs[0].ly > 0xE0) {
                b |= 0x4000;
            }
        }
    } else {
        b = 0;
        D_8016A3A0_padBufs[0].ly = 0x80;
        D_8016A3A0_padBufs[0].lx = 0x80;
        D_8016A3A0_padBufs[0].ry = 0x80;
        D_8016A3A0_padBufs[0].rx = 0x80;
    }

    {
        u32 o1 = D_80135D34_pad1Held;
        D_80135D34_pad1Held = b;
        D_80135DA4_pad1Pressed = b & ~o1;
    }

    if (D_80135E2C_padState[1] == 2) {
        { PadRecv *q = D_8016A3A0_padBufs; q++; b = ~((q->btn[0] << 8) | q->btn[1]); }
    } else {
        b = 0;
    }

    if (D_80135E2C_padState[1] == 2 && (*(s16 *)&D_8016A3A0_padBufs[1].status & 0xF0FF) == 0x7000) {
        if (useAnalog != 0) {
            if (D_8016A3A0_padBufs[1].lx < 0x20) {
                b |= 0x8000;
            }

            if (D_8016A3A0_padBufs[1].lx > 0xE0) {
                b |= 0x2000;
            }

            if (D_8016A3A0_padBufs[1].ly < 0x20) {
                b |= 0x1000;
            }

            if (D_8016A3A0_padBufs[1].ly > 0xE0) {
                b |= 0x4000;
            }
        }
    } else {
        b = 0;
        D_8016A3A0_padBufs[1].ly = 0x80;
        D_8016A3A0_padBufs[1].lx = 0x80;
        D_8016A3A0_padBufs[1].ry = 0x80;
        D_8016A3A0_padBufs[1].rx = 0x80;
    }

    old = D_80135D38_pad2Held;
    D_80135D38_pad2Held = b;
    D_8016A468_padAct[0].smallMotor = 0;
    D_8016A468_padAct[0].largeMotor = 0;
    D_8016A468_padAct[1].smallMotor = 0;
    D_8016A468_padAct[1].largeMotor = 0;
    D_80135DA8_pad2Pressed = b & ~old;
    D_80135D20_padHeld = D_80135D34_pad1Held | b;
    D_80135D8C_padPressed = D_80135DA4_pad1Pressed | D_80135DA8_pad2Pressed;
}
