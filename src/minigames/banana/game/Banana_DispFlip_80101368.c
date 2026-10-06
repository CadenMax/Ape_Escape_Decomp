#include "ctx.h"

typedef struct SubA {
    u8 pad[0x5C];
} SubA;

typedef struct SubB {
    u8 pad[0x14];
} SubB;

typedef struct Struct80101368 {
    u8 ot[0x80];                        // two 16-entry ordering tables, [0] at +0, [1] at +0x40
    void *curOt;                        // ordering table being filled this frame (ot[bufIndex])
    u8 bufIndex;                        // double-buffer index 0/1
    u8 pad85[7];
    SubA drawEnv[2];                    // DRAWENV per buffer (LIBGPU.H)
    SubB dispEnv[2];                    // DISPENV per buffer (LIBGPU.H)
} Struct80101368;

extern void func_80110F90(s32);
extern void DrawSync_8010886C(s32);
extern void PutDrawEnv_80108ED0(SubA *);
extern void func_8010909C(SubB *);
extern void DrawOTag_80108E60(void *);
extern void ClearOTag_80108C90(void *, s32);

void Banana_DispFlip_80101368(Struct80101368 *disp) {
    void *ot;

    func_80110F90(0);
    DrawSync_8010886C(0);
    PutDrawEnv_80108ED0(&disp->drawEnv[disp->bufIndex]);
    func_8010909C(&disp->dispEnv[disp->bufIndex ^ 1]);
    DrawOTag_80108E60(disp->curOt);
    disp->bufIndex = (disp->bufIndex == 0);
    // volatile: forces bufIndex to be reloaded after the store above; needed for the byte match
    ot = (u8 *)disp + (*(volatile u8 *)&disp->bufIndex << 6);
    disp->curOt = ot;
    ClearOTag_80108C90(ot, 0x10);
}
