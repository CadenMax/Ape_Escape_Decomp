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

// Psy-Q LIBPAD padif.obj internal, a close variant of main's LIBPAD_PADIF_120 (0.95 op match; 48 vs 43 instructions): port-interface helper.
s32 LibPad_intFuncSize_801138BC(PadPort *p) {
    s32 r;

    if (D_80118C80_sendAuto) {
        D_80118C18_padFuncSendAuto((s32)p->unkC + 0x1E0);
        D_80118C18_padFuncSendAuto((s32)p->unkC + 0x2D0);
    }

    r = LibPad_padSioRW2_80112B34(p, p->cmd ? 0 : D_80118C4C_padModeMtap);
    if (r < 0) {
        return r;
    }

    if (!(r & 0xF0)) {
        return -9;
    }

    D_80118C78_sioBytesLeft = (r & 0xF) << 1;
    if (D_80118C78_sioBytesLeft == 0) {
        D_80118C78_sioBytesLeft = 0x20;
    }

    return 0;
}
