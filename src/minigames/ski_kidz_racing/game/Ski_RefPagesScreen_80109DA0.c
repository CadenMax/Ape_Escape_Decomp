// These functions are declared below with the call types this file's shipped code needs, not from their headers.
#define DECLARES_Ski_ClearFrameBuffers_8011EB8C
#include "ctx.h"
#include "ski.h"
#include "padbuttons.h"

// Declared as taking 1 argument (the definition takes none): the shipped code in this file needs it.
void Ski_ClearFrameBuffers_8011EB8C(s32);

extern u8 *D_801403FC_terrainPrimBufs;
extern u8 *D_80140440_courseData;
extern u8 T_80100000[];
extern s16 D_801403F8_raceFlags;
extern s32 D_801403B0_pad2Held;
extern s32 D_801403A8_pad1Held;
extern s32 D_80140394_padHeld;
extern s32 D_80140434_padPressed;
extern s16 D_80179C2C[5]; // [0] and [4] set 0 here; nothing reads the array
extern void Ski_ResetOTs_80123760(void);
extern void Ski_UpdatePads_8011F930(void);
extern void DrawSync(s32);
extern void VSync(s32);
extern s32 Ski_ReadPadButtons_80123710(s32);
extern s16 Ski_PlaySE_8011F2E0(s16 idx);
extern void SetDispMask(s32);

void Ski_RefPagesScreen_80109DA0(void) {
    u8 *m;
    s16 sel;
    s16 old;
    s32 btn;
    s32 prev;

    Ski_PlayMenuBGM_8010A094();

    if (D_801403FC_terrainPrimBufs != 0) {
        Ski_Free_8011F0D4(D_801403FC_terrainPrimBufs);
        D_801403FC_terrainPrimBufs = 0;
    }

    if (D_80140440_courseData != 0) {
        Ski_FreeIfSet_8011F198(D_80140440_courseData);
        D_80140440_courseData = 0;
    }

    m = Ski_LoadFile_8011E4E0((char *)T_80100000, 0);
    D_801403F8_raceFlags = 0;
    Ski_ResetOTs_80123760();
    sel = 0;
    D_801403B0_pad2Held = -1;
    D_801403A8_pad1Held = -1;
    D_80140394_padHeld = -1;
    Ski_ShowRefPage_80109B60((s32 *)m, 0);

    for (;;) {
        Ski_UpdatePads_8011F930();
        DrawSync(0);
        VSync(0);
        D_80179C2C[0] = 0;
        D_80179C2C[4] = 0;
        btn = Ski_ReadPadButtons_80123710(0) | Ski_ReadPadButtons_80123710(1);
        prev = D_80140394_padHeld;
        D_80140394_padHeld = btn;
        D_80140434_padPressed = btn & ~prev;
        old = sel;

        if (D_80140434_padPressed & PAD_LEFT) {
            sel--;
            if (sel < 0) {
                sel = 3;
            }
        }

        if (D_80140434_padPressed & PAD_RIGHT) {
            sel++;
            if (sel >= 4) {
                sel = 0;
            }
        }

        if (D_80140434_padPressed & (PAD_CIRCLE | PAD_CROSS | PAD_START)) {
            break;
        }

        if (old != sel) {
            Ski_PlaySE_8011F2E0(1);
            Ski_ShowRefPage_80109B60((s32 *)m, sel);
        }
    }

    VSync(0);
    SetDispMask(1);
    Ski_ClearFrameBuffers_8011EB8C(0);
    Ski_FreeIfSet_8011F198(m);
    Ski_PlaySE_8011F2E0(0);
}
