// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_8011CAE0_vsyncParam
#include "ctx.h"
#include "mini3_libpad.h"

typedef struct {
    s32 unk0;
    s32 (*intFunc)(void);               // service routine (LibPad_intPad_801123F0)
    s32 (*checkFunc)(void);             // condition routine (LibPad_isVsync_80112388)
    s32 unkC;
} PadCb;

// Declared as `PadCb D_8011CAE0_vsyncParam` (mini3_libpad.h declares `u8 D_8011CAE0_vsyncParam[]`): the shipped code in
// this file needs it.
extern PadCb D_8011CAE0_vsyncParam;

// Psy-Q LIBPAD _padSetVsyncParam, op-for-op twin of main 0x8002C0D8.
void LibPad_padSetVsyncParam_8011235C(void) {
    D_8011CAE0_vsyncParam.intFunc = LibPad_intPad_801123F0;
    D_8011CAE0_vsyncParam.checkFunc = LibPad_isVsync_80112388;
    D_8011CAE0_vsyncParam.unk0 = 0;
    D_8011CAE0_vsyncParam.unkC = 0;
}
