// mini2_inline.h's frame step declares ClearOTag and AddPrims with the call types this unit's shipped code needs.
// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_ClearOTag
#define DECLARES_AddPrims
#define DECLARES_D_80135D08_gameFlags
#include "ctx.h"
#include "libetc.h"

// Declared as `s16 D_80135D08_gameFlags` (boxing.h declares `u16 D_80135D08_gameFlags`): the shipped code in this file
// needs it.
extern s16 D_80135D08_gameFlags;

#define MINI2_FRAME_STEP_A
#include "mini2_inline.h"
#include "boxing.h"

s16 Boxing_RunDemo_80116B00(void) {
    s16 i;
    s16 r;
    s16 sel;

    r = 0;
    D_80135E2A_cpuStrength = 0;
    D_80135D00_frameCount = 0;
    D_80135D20_padHeld = -1;
    DrawSync(0);
    VSync(0);
    sel = r;
    D_80135E4A_notPaused = 1;
    D_80135E34_menuCursor = 0;
    D_80135E36_menuTimer = 0;
    Boxing_StartCameraOrbit_80110364(0x80);
    D_80135D08_gameFlags = (D_80135D08_gameFlags & 0xFF) | 0x400;
    i = r;
    Boxing_ResetRound_8010A19C();
    D_80135D1A_sceneTimer = 0;

    do {
        frame_step_a();
        sel = Boxing_TitleMenu_801168C0(sel);
        if (sel & 0xFF00) {
            r = sel;
            break;
        }

        i++;
    } while (i < 100);

    if (r == 0) {
        Boxing_PlaySE_80112038(0xD);
        D_80135E1C_clockSeconds = 0;
        D_80135E44_secondFrames = 0x32;
        D_80135D1A_sceneTimer = 0;
        D_80135D08_gameFlags = D_80135D08_gameFlags & 0xFF;

        do {
            frame_step_a();
            sel = Boxing_TitleMenu_801168C0(sel);
            if (sel & 0xFF00) {
                r = sel;
                break;
            }

            if (sel == 0) {
                if (D_80135E44_secondFrames != 0) {
                    D_80135E44_secondFrames--;
                } else {
                    D_80135E44_secondFrames = 0x32;
                    D_80135E1C_clockSeconds++;
                    if (D_80135E1C_clockSeconds >= 0x3C) {
                        break;
                    }
                }
            }
        } while (!(D_80135D08_gameFlags & 0xC000));
    }

    return r;
}
