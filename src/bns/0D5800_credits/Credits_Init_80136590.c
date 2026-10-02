#include "ctx.h"

typedef struct {
    u8 phase;                           // 2 at Credits_Init; 1 once the end of the staff text is above y 0x99: the scroll stops and the ending runs (endTimer, fadeOut)
    s16 scroll;                         // text scroll: the first line is drawn at y 0xF0 - scroll; +1 per frame until phase 1
    s32 unk4;
    s32 pictureTimer;                   // frames until the next picture: reloaded 0x26C (docs/credits.md "cross-faded every 0x26C frames"), 0x3C at init, 0x249F00 after the last
    s32 unkC;
    s32 pictureFade;                    // cross-fade counter: 0x10 when a picture changes, counted down to 0; sets the sprite brightness
    s32 nextPicture;                    // index of the next picture for Credits_LoadPicture_80136494 (0-5), +1 after each; 6 starts the last fade, 7 = done
    s32 pictureSlot;                    // VRAM slot 0/1 of the picture shown: toggled before each load, passed as LoadPicture slot, indexes D_80137988_pictureTpages / D_8013798C_pictureCluts
    s32 endTimer;                       // frames since phase 1: 0x21C starts fadeOut, 0x258 fades the BGM, 0x30D ends the module
    s32 fadeOut;                        // screen fade to black: 0x3C at endTimer 0x21C, counted down to 1; a subtractive full-screen tile of 0xFF - fadeOut*4
} Struct801380C0;

typedef struct {
    s8 data[8];
} Struct8;

extern Struct801380C0 D_801380C0_creditsState;
extern Struct8 D_80137838_vramClearRect;

extern void func_80028870(Struct8 *, int, int, int);
extern void func_800286EC(int);

void Credits_Init_80136590(void) {
    Struct8 rect;

    D_801380C0_creditsState.phase = 2;
    D_801380C0_creditsState.unk4 = 0;
    D_801380C0_creditsState.pictureTimer = 0x3C;
    D_801380C0_creditsState.unkC = 0;
    D_801380C0_creditsState.scroll = 0;
    D_801380C0_creditsState.pictureFade = 0;
    D_801380C0_creditsState.nextPicture = 0;
    D_801380C0_creditsState.pictureSlot = 0;
    D_801380C0_creditsState.endTimer = 0;
    D_801380C0_creditsState.fadeOut = 0;
    rect = D_80137838_vramClearRect;
    func_80028870(&rect, 0, 0, 0);
    func_800286EC(0);
}
