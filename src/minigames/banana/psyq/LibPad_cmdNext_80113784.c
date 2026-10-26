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

// Psy-Q LIBPAD padcmd.obj internal, same logic as main's LIBPAD_PADCMD_BE8 run, with the port-struct byte fields one lower (0x36/0x35 vs main's 0x37/0x36), a different LIBPAD build: small command-setup helper.
void LibPad_cmdNext_80113784(PadPort *p) {
    p->cmd = 0x4B;
    p->cmdData = 0;
    p->cmdLen = 0;
}
