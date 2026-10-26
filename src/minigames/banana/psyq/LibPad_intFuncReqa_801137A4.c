#include "ctx.h"
#include "mini3_libpad.h"

extern s32 (*D_80118C18_padFuncSendAuto)();
extern s32 D_80118C80_sendAuto;
extern s32 D_80118C40_padSioChan;
extern s32 D_80118C50_padChanStart;
extern s32 D_80118C3C_padGunExec;
extern void (*D_80118C30_padFuncGetGunPos)(void);
extern void (*D_80118C2C_padFuncSetGunPort)(void);
extern s32 D_80118C4C_padModeMtap;
extern s32 D_80118C78_sioBytesLeft;
extern s32 (*D_80118C08_padFuncGetTxd)(PadPort *, s32);
extern s32 LibPad_padSioRW_8011295C(PadPort *, s32);
extern s32 LibPad_padSioRW2_80112B34(PadPort *, s32);

// Psy-Q LIBPAD padif.obj internal, a variant of main's LIBPAD_PADIF_0 (0.88 op match; 16 vs 18 instructions): port-interface helper.
void LibPad_intFuncReqa_801137A4(PadPort *p) {
    D_80118C80_sendAuto = D_80118C18_padFuncSendAuto(p);
    LibPad_padSioRW_8011295C(p, -2);
}
