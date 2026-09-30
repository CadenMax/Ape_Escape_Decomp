#include "ctx.h"
#include "zako.h"

extern ZakoGen D_800E7860_zakoGen;
extern void (*D_800B8DE0_zakoFrameHooks[])(void);

void Zako_RunFrameHooks_8005762C(void) {
    s32 i;

    for (i = 0; i < D_800E7860_zakoGen.hookCount; i++) {
        D_800B8DE0_zakoFrameHooks[i]();
    }
}
