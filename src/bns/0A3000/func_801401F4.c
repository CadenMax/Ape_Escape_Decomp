#include "ctx.h"

typedef struct Unk80144AD0 {
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0C;
    s32 unk10;
} Unk80144AD0;

extern Unk80144AD0 D_80144AD0[];

extern void func_80140310(void);
extern void Zako_AddFrameHook_800575A8(void (*func)(void));

void func_801401F4(void) {
    s32 i;

    for (i = 5; i >= 0; i--) {
        D_80144AD0[i].unk10 = 0;
    }
    Zako_AddFrameHook_800575A8(&func_80140310);
}
