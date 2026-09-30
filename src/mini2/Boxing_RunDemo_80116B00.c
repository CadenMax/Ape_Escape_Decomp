#include "ctx.h"

extern s16 D_800BCE04;
#define MINI2_FRAME_STEP_A
#include "mini2_inline.h"

extern s16 D_800BCF26;
extern s16 D_800BCDFC;
extern s32 D_800BCE1C;
extern s16 D_800BCE16;
extern s16 D_800BCF18;
extern s16 D_800BCF40;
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
    D_800BCF26 = 0;
    D_800BCDFC = 0;
    D_800BCE1C = -1;
    func_801196E4(0);
    func_801209D8(0);
    sel = r;
    D_800BCF46 = 1;
    D_800BCF30 = 0;
    D_800BCF32 = 0;
    Boxing_StartCameraOrbit_80110364(0x80);
    D_800BCE04 = (D_800BCE04 & 0xFF) | 0x400;
    i = r;
    Boxing_ResetRound_8010A19C();
    D_800BCE16 = 0;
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
    D_800BCF18 = 0;
    D_800BCF40 = 0x32;
    D_800BCE16 = 0;
    D_800BCE04 = D_800BCE04 & 0xFF;
    do {
        frame_step_a();
        sel = Boxing_TitleMenu_801168C0(sel);
        if (sel & 0xFF00) {
            r = sel;
            break;
        }
        if (sel == 0) {
            if (D_800BCF40 != 0) {
                D_800BCF40--;
            } else {
                D_800BCF40 = 0x32;
                D_800BCF18++;
                if (D_800BCF18 >= 0x3C) {
                    break;
                }
            }
        }
    } while (!(D_800BCE04 & 0xC000));
end:
    return r;
}
