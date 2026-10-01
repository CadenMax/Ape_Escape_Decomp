#include "ctx.h"

extern s16 D_800BCE04_gameFlags;
#define MINI2_FRAME_STEP_A
#include "mini2_inline.h"

extern s16 D_800BCF26_cpuStrength;
extern s16 D_800BCDFC_frameCount;
extern s32 D_800BCE1C_padHeld;
extern s16 D_800BCE16_sceneTimer;
extern s16 D_800BCF18_clockSeconds;
extern s16 D_800BCF40_secondFrames;
extern void func_801196E4(s32);
extern void func_801209D8(s32);
extern void Boxing_StartCameraOrbit_80110364(s32);
extern void Boxing_ResetRound_8010A19C(void);
extern s16 Boxing_TitleMenu_801168C0(s16);

s16 Boxing_RunDemo_80116B00(void) {
    s16 i;
    s16 r;
    s16 sel;

    r = 0;
    D_800BCF26_cpuStrength = 0;
    D_800BCDFC_frameCount = 0;
    D_800BCE1C_padHeld = -1;
    func_801196E4(0);
    func_801209D8(0);
    sel = r;
    D_800BCF46_notPaused = 1;
    D_800BCF30_menuCursor = 0;
    D_800BCF32_menuTimer = 0;
    Boxing_StartCameraOrbit_80110364(0x80);
    D_800BCE04_gameFlags = (D_800BCE04_gameFlags & 0xFF) | 0x400;
    i = r;
    Boxing_ResetRound_8010A19C();
    D_800BCE16_sceneTimer = 0;
    do {
        frame_step_a();
        sel = Boxing_TitleMenu_801168C0(sel);
        if (sel & 0xFF00) {
            r = sel;
            break;
        }
        i++;
    } while (i < 100);
    if (r != 0) {
        goto end;
    }
    Boxing_PlaySE_80112038(0xD);
    D_800BCF18_clockSeconds = 0;
    D_800BCF40_secondFrames = 0x32;
    D_800BCE16_sceneTimer = 0;
    D_800BCE04_gameFlags = D_800BCE04_gameFlags & 0xFF;
    do {
        frame_step_a();
        sel = Boxing_TitleMenu_801168C0(sel);
        if (sel & 0xFF00) {
            r = sel;
            break;
        }
        if (sel == 0) {
            if (D_800BCF40_secondFrames != 0) {
                D_800BCF40_secondFrames--;
            } else {
                D_800BCF40_secondFrames = 0x32;
                D_800BCF18_clockSeconds++;
                if (D_800BCF18_clockSeconds >= 0x3C) {
                    break;
                }
            }
        }
    } while (!(D_800BCE04_gameFlags & 0xC000));
end:
    return r;
}
