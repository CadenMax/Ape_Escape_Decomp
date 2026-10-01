#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct800B9880;

extern Struct800B9880 D_800B9880_vsyncFlip;

extern void Gfx_WaitFlip_8005DEBC(void);

void Gfx_QueueFlip_8005DF10(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    Gfx_WaitFlip_8005DEBC();
    D_800B9880_vsyncFlip.unk4 = arg0;
    D_800B9880_vsyncFlip.unk8 = arg1;
    D_800B9880_vsyncFlip.unkC = arg2;
    D_800B9880_vsyncFlip.unk10 = arg3;
    D_800B9880_vsyncFlip.unk2 = 1;
}
