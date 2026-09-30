#include "ctx.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    void (*ctrl)(s32);
} GpuCw;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 debug;
    u8 pad3[0x6C - 3];
    u8 disp[0x14];
} GEnv;

extern GEnv D_80116448;
extern GpuCw *D_80116440;
extern void (*D_80116444)(void *, s32);
extern u8 D_8010035C[];
extern void func_8010B4D4(void *, s32, s32);

void SetDispMask_801087D4(s32 mask) {
    if (D_80116448.debug >= 2) {
        D_80116444(D_8010035C, mask);
    }
    if (mask == 0) {
        func_8010B4D4(D_80116448.disp, -1, 0x14);
    }
    D_80116440->ctrl(mask ? 0x03000000 : 0x03000001);
}
