#include "ctx.h"

typedef struct {
    s32 unk0;
    s32 (*unk4)(void);
    s32 (*unk8)(void);
    s32 unkC;
} PadCb;

extern PadCb D_8011CAE0_vsyncParam;

s32 LibPad_isVsync_80112388(void);
s32 LibPad_intPad_801123F0(void);

// Psy-Q LIBPAD _padSetVsyncParam, op-for-op twin of main 0x8002C0D8.
void LibPad_padSetVsyncParam_8011235C(void) {
    D_8011CAE0_vsyncParam.unk4 = LibPad_intPad_801123F0;
    D_8011CAE0_vsyncParam.unk8 = LibPad_isVsync_80112388;
    D_8011CAE0_vsyncParam.unk0 = 0;
    D_8011CAE0_vsyncParam.unkC = 0;
}
