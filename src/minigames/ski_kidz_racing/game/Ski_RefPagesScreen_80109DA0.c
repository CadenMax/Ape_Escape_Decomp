#include "ctx.h"

extern u8 *D_801403FC_skyBuf;
extern u8 *D_80140440_courseData;
extern u8 T_80100000[];
extern s16 D_801403F8_raceFlags;
extern s32 D_801403B0_pad2Held;
extern s32 D_801403A8_pad1Held;
extern s32 D_80140394_padHeld;
extern s32 D_80140434_padPressed;
extern s16 D_80179C2C[5];
extern void Ski_PlayMenuBGM_8010A094(void);
extern void Ski_Free_8011F0D4(u8 *);
extern void Ski_FreeIfSet_8011F198(u8 *);
extern u8 *Ski_LoadFile_8011E4E0(u8 *, s32);
extern void Ski_ResetOTs_80123760(void);
extern void Ski_ShowRefPage_80109B60(u8 *, s32);
extern void Ski_UpdatePads_8011F930(void);
extern void func_801251F4(s32);
extern void func_8012C4F8(s32);
extern s32 Ski_ReadPadButtons_80123710(s32);
extern void Ski_PlaySE_8011F2E0(s32);
extern void func_8012515C(s32);
extern void Ski_ClearFrameBuffers_8011EB8C(s32);

void Ski_RefPagesScreen_80109DA0(void) {
    u8 *m;
    s16 sel;
    s16 old;
    s32 btn;
    s32 prev;

    Ski_PlayMenuBGM_8010A094();
    if (D_801403FC_skyBuf != 0) {
        Ski_Free_8011F0D4(D_801403FC_skyBuf);
        D_801403FC_skyBuf = 0;
    }
    if (D_80140440_courseData != 0) {
        Ski_FreeIfSet_8011F198(D_80140440_courseData);
        D_80140440_courseData = 0;
    }
    m = Ski_LoadFile_8011E4E0(T_80100000, 0);
    D_801403F8_raceFlags = 0;
    Ski_ResetOTs_80123760();
    sel = 0;
    D_801403B0_pad2Held = -1;
    D_801403A8_pad1Held = -1;
    D_80140394_padHeld = -1;
    Ski_ShowRefPage_80109B60(m, 0);
    for (;;) {
        Ski_UpdatePads_8011F930();
        func_801251F4(0);
        func_8012C4F8(0);
        D_80179C2C[0] = 0;
        D_80179C2C[4] = 0;
        btn = Ski_ReadPadButtons_80123710(0) | Ski_ReadPadButtons_80123710(1);
        prev = D_80140394_padHeld;
        D_80140394_padHeld = btn;
        D_80140434_padPressed = btn & ~prev;
        old = sel;
        if (D_80140434_padPressed & 0x8000) {
            sel--;
            if (sel < 0) {
                sel = 3;
            }
        }
        if (D_80140434_padPressed & 0x2000) {
            sel++;
            if (sel >= 4) {
                sel = 0;
            }
        }
        if (D_80140434_padPressed & 0x860) {
            break;
        }
        if (old != sel) {
            Ski_PlaySE_8011F2E0(1);
            Ski_ShowRefPage_80109B60(m, sel);
        }
    }
    func_8012C4F8(0);
    func_8012515C(1);
    Ski_ClearFrameBuffers_8011EB8C(0);
    Ski_FreeIfSet_8011F198(m);
    Ski_PlaySE_8011F2E0(0);
}
