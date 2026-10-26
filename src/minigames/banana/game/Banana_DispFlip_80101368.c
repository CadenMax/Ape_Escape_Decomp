#include "ctx.h"
#include "banana.h"

extern void VSync(s32);
extern void DrawSync_8010886C(s32);
extern void PutDrawEnv_80108ED0(DRAWENV *);
extern void PutDispEnv(DISPENV *);
extern void DrawOTag_80108E60(void *);
extern u32 *ClearOTag_80108C90(u32 *ot, s32 n);

void Banana_DispFlip_80101368(BananaDisp *disp) {
    void *ot;

    VSync(0);
    DrawSync_8010886C(0);
    PutDrawEnv_80108ED0(&disp->drawEnv[disp->bufIndex]);
    PutDispEnv(&disp->dispEnv[disp->bufIndex ^ 1]);
    DrawOTag_80108E60(disp->curOt);
    disp->bufIndex = (disp->bufIndex == 0);
    // volatile: forces bufIndex to be reloaded after the store above; needed for the byte match
    ot = (u8 *)disp + (*(volatile u8 *)&disp->bufIndex << 6);
    disp->curOt = ot;
    ClearOTag_80108C90(ot, 0x10);
}
