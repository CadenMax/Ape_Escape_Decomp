#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 motor0;                          // PadSetAct buffer byte: [0] on a PadStateStable (6) pad, [1] on a FindCTP1 (2) pad whose 3-byte buffer starts at +1 (Ski_UpdatePads_8011F930); zeroed each frame
    u8 motor1;                          // PadSetAct buffer byte: [1] on a PadStateStable pad, [2] on a FindCTP1 pad; zeroed each frame
    u8 pad4[4];
} E8;

typedef struct {
    s16 hdr;
    u8 b2;
    u8 b3;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 b7;
    u8 pad8[0x1A];
} Pad;

typedef struct {
    u8 b[0x14];
} DispEnv;

typedef struct {
    u8 b[0x5C];
} DrawEnv;

extern volatile u16 D_800BCFCA_vsyncFlags;
extern s16 D_800BCE98_bufIdx;
extern u8 *D_800BCE6C_curOt;
extern u8 *D_800BCE08_curOt2;
extern u8 *D_800BCEE0_ot2Bufs[2];
extern u16 D_800BCEC0_raceFlags;
extern s16 D_800BCEB8_leftStickX[2];
extern s16 D_800BCEBC_leftStickY[2];
extern s16 D_800BCECC_rightStickX[2];
extern s16 D_800BCED0_rightStickY[2];
extern s16 D_800BCFC0_padState[2];
extern s16 D_800BCE8C_stickX;
extern s16 D_800BCE8E_stickY;
extern u32 D_800BCE70_pad1Held;
extern u32 D_800BCE78_pad2Held;
extern u32 D_800BCF18_pad1Pressed;
extern u32 D_800BCF1C_pad2Pressed;
extern u32 D_800BCE5C_padHeld;
extern u32 D_800BCEFC_padPressed;
extern volatile u16 D_800BCFAC_vsyncCount;
extern u8 D_80142C28_otBufs[][0x1100];
extern Pad D_80179BD0_padBufs[];
extern E8 D_80179C28_padAct[];
extern DispEnv D_80179C58_dispEnvs[];
extern DrawEnv D_80179C80_drawEnvs[];
extern void func_8012C4F8(s32);
extern void func_80125618(u8 *, s32);
extern void Ski_ApplyStickDeadzone_8011E304(s32, s32);
extern s32 func_801251F4(s32);
extern void func_80125A24(DispEnv *);
extern void func_80125858(DrawEnv *);
extern void func_801257E8(u8 *);
extern void Ski_StepBGMFade_8011F500(void);
extern void Snd_Tick_8012D298(void);

// Pressed-button masks: D_800BCE70_pad1Held/D_800BCF18_pad1Pressed for pad 1, D_800BCE78_pad2Held/D_800BCF1C_pad2Pressed for pad 2, D_800BCE5C_padHeld/D_800BCEFC_padPressed combined (held/new). Stick-as-dpad when stick != 0.
void Ski_StartFrame_8011FADC(s16 stick) {
    s16 i;
    s32 k;
    s32 v;
    u32 b;
    u32 old;

    D_800BCFCA_vsyncFlags |= 5;
    while (D_800BCFCA_vsyncFlags & 4) {
        func_8012C4F8(0);
    }
    D_800BCE98_bufIdx = (D_800BCE98_bufIdx ^ 1) & 1;
    D_800BCE6C_curOt = D_80142C28_otBufs[D_800BCE98_bufIdx];
    D_800BCE08_curOt2 = D_800BCEE0_ot2Bufs[D_800BCE98_bufIdx];
    func_80125618(D_800BCE6C_curOt, 0x440);
    if (D_800BCEC0_raceFlags & 0x400) {
        func_80125618(D_800BCE08_curOt2, 0x440);
    }
    D_80179C28_padAct[0].motor0 = 0;
    D_80179C28_padAct[0].motor1 = 0;
    D_80179C28_padAct[1].motor0 = 0;
    D_80179C28_padAct[1].motor1 = 0;
    D_800BCFCA_vsyncFlags &= 0xFFFA;
    for (i = 0; i < 2; i++) {
        if (D_800BCFC0_padState[i] != 2 || (D_80179BD0_padBufs[i].hdr & 0xF0FF) != 0x7000) {
            D_80179BD0_padBufs[i].b2 = D_80179BD0_padBufs[i].b3 = 0xFF;
            D_800BCEB8_leftStickX[i] = D_800BCEBC_leftStickY[i] = D_800BCECC_rightStickX[i] = D_800BCED0_rightStickY[i] = 0;
        } else {
            Ski_ApplyStickDeadzone_8011E304(D_80179BD0_padBufs[i].b6 - 0x80, D_80179BD0_padBufs[i].b7 - 0x80);
            D_800BCEB8_leftStickX[i] = D_800BCE8C_stickX;
            D_800BCEBC_leftStickY[i] = D_800BCE8E_stickY;
            Ski_ApplyStickDeadzone_8011E304(D_80179BD0_padBufs[i].b4 - 0x80, D_80179BD0_padBufs[i].b5 - 0x80);
            D_800BCECC_rightStickX[i] = D_800BCE8C_stickX;
            D_800BCED0_rightStickY[i] = D_800BCE8E_stickY;
        }
        k = i & 1;
        if (D_800BCFC0_padState[k] != 2) {
            b = 0;
        } else {
            b = ~((D_80179BD0_padBufs[k].b2 << 8) | D_80179BD0_padBufs[k].b3);
        }
        if (stick != 0) {
            k = D_800BCEB8_leftStickX[i];
            if (k < -0x40) {
                b |= 0x8000;
            }
            if (k > 0x40) {
                b |= 0x2000;
            }
            k = D_800BCEBC_leftStickY[i];
            if (k < -0x40) {
                b |= 0x1000;
            }
            if (k > 0x40) {
                b |= 0x4000;
            }
        }
        if (i == 0) {
            u32 o1 = D_800BCE70_pad1Held;
            D_800BCE70_pad1Held = b;
            D_800BCF18_pad1Pressed = b & ~o1;
        } else {
            u32 o2 = D_800BCE78_pad2Held;
            D_800BCE78_pad2Held = b;
            D_800BCF1C_pad2Pressed = b & ~o2;
        }
    }
    D_800BCE5C_padHeld = D_800BCE70_pad1Held | D_800BCE78_pad2Held;
    D_800BCEFC_padPressed = D_800BCF18_pad1Pressed | D_800BCF1C_pad2Pressed;
}

