#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 smallMotor;                      // actuator byte 0 of PadSetAct(port, &smallMotor, 2) (DualShock; PadSetActAlign table 00 01 FF..): 1 while D_80135E38_vibSmallTimer runs; for the PadGetState 2 pad (PadSetAct from &unk1, 3 bytes) a D_8012EE20_vibPatterns 0/1 byte
    u8 largeMotor;                      // actuator byte 1 (DualShock; PadSetActAlign table 00 01 FF..): D_80135E3C_vibLevel, which D_80135E40_vibLargeTimer raises to timer + 0x80 (max 0xFF)
    u8 pad4[4];
} E8;

// A pad's receive buffer (PadInitDirect), 0x22 bytes: status and id as one halfword, the buttons, then the
// analog stick bytes.
typedef struct {
    s16 w;
    u8 b2;
    u8 b3;
    u8 unk4[4];
    u8 pad8[0x1A];
} Pad22;

extern volatile u16 D_80135E30_vsyncFlags;
extern s16 D_80135D98_bufIdx;
extern u32 *D_80135D50_hudOt;
extern u32 *D_80135D90_curOt;
extern u32 *D_80135D94_curOt2;
extern s16 D_80135E2C_padState[2];
extern u32 D_80135D34_pad1Held;
extern u32 D_80135D38_pad2Held;
extern u32 D_80135DA4_pad1Pressed;
extern u32 D_80135DA8_pad2Pressed;
extern u32 D_80135D20_padHeld;
extern u32 D_80135D8C_padPressed;
extern u32 D_801473D0_hudOts[][0x10];
extern u32 D_801477A0_ots[][2][0x400];
extern Pad22 D_8016A3A0_padBufs[];
extern E8 D_8016A468_padAct[];
extern void VSync(s32);
extern void Boxing_PollPads_80113448(void);
extern void ClearOTag(u32 *, s32);
extern void Boxing_ResetPrimBuffer_80104CD8(void);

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
        b = ~((D_8016A3A0_padBufs[0].b2 << 8) | D_8016A3A0_padBufs[0].b3);
    } else {
        b = 0;
    }

    if (D_80135E2C_padState[0] == 2 && (D_8016A3A0_padBufs[0].w & 0xF0FF) == 0x7000) {
        if (useAnalog != 0) {
            if (D_8016A3A0_padBufs[0].unk4[2] < 0x20) {
                b |= 0x8000;
            }

            if (D_8016A3A0_padBufs[0].unk4[2] > 0xE0) {
                b |= 0x2000;
            }

            if (D_8016A3A0_padBufs[0].unk4[3] < 0x20) {
                b |= 0x1000;
            }

            if (D_8016A3A0_padBufs[0].unk4[3] > 0xE0) {
                b |= 0x4000;
            }
        }
    } else {
        b = 0;
        D_8016A3A0_padBufs[0].unk4[3] = 0x80;
        D_8016A3A0_padBufs[0].unk4[2] = 0x80;
        D_8016A3A0_padBufs[0].unk4[1] = 0x80;
        D_8016A3A0_padBufs[0].unk4[0] = 0x80;
    }

    {
        u32 o1 = D_80135D34_pad1Held;
        D_80135D34_pad1Held = b;
        D_80135DA4_pad1Pressed = b & ~o1;
    }

    if (D_80135E2C_padState[1] == 2) {
        { Pad22 *q = D_8016A3A0_padBufs; q++; b = ~((q->b2 << 8) | q->b3); }
    } else {
        b = 0;
    }

    if (D_80135E2C_padState[1] == 2 && (*(s16 *)&D_8016A3A0_padBufs[1] & 0xF0FF) == 0x7000) {
        if (useAnalog != 0) {
            if (D_8016A3A0_padBufs[1].unk4[2] < 0x20) {
                b |= 0x8000;
            }

            if (D_8016A3A0_padBufs[1].unk4[2] > 0xE0) {
                b |= 0x2000;
            }

            if (D_8016A3A0_padBufs[1].unk4[3] < 0x20) {
                b |= 0x1000;
            }

            if (D_8016A3A0_padBufs[1].unk4[3] > 0xE0) {
                b |= 0x4000;
            }
        }
    } else {
        b = 0;
        D_8016A3A0_padBufs[1].unk4[3] = 0x80;
        D_8016A3A0_padBufs[1].unk4[2] = 0x80;
        D_8016A3A0_padBufs[1].unk4[1] = 0x80;
        D_8016A3A0_padBufs[1].unk4[0] = 0x80;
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
