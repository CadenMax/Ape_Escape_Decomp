#include "ctx.h"

typedef struct UnkD_800E7860 {
    u8 unk0[5];
    u8 unk5;
} UnkD_800E7860;

extern UnkD_800E7860 D_800E7860_zakoGen;
extern void (*D_800B8DE0_zakoFrameHooks[])(void);

void Zako_RunFrameHooks_8005762C(void) {
    s32 i;

    for (i = 0; i < D_800E7860_zakoGen.unk5; i++) {
        D_800B8DE0_zakoFrameHooks[i]();
    }
}
