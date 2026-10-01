#include "ctx.h"

typedef struct {
    u8 pad0[0xC];
    s32 unkC;
    u8 pad10[0x2C - 0x10];
    s32 unk2C;
    u8 pad30[0x35 - 0x30];
    u8 unk35;
    u8 unk36;
    u8 pad37[0x3C - 0x37];
    u8 *unk3C;
} Port;

extern s32 (*D_80118C18_padFuncSendAuto)();
extern s32 D_80118C80_sendAuto;
extern s32 D_80118C40_padSioChan;
extern s32 D_80118C50_padChanStart;
extern s32 D_80118C3C_padGunExec;
extern void (*D_80118C30_padFuncGetGunPos)(void);
extern void (*D_80118C2C_padFuncSetGunPort)(void);
extern s32 D_80118C4C_padModeMtap;
extern s32 D_80118C78_sioReadSize;
extern s32 (*D_80118C08_padFuncGetTxd)(Port *, s32);
extern s32 LibPad_padSioRW_8011295C(Port *, s32);
extern s32 LibPad_padSioRW2_80112B34(Port *, s32);

// Psy-Q LIBPAD padcmd.obj internal, same code as main's LIBPAD_PADCMD_BE8 run: small command-setup helper.
void LibPad_cmdNext_80113784(Port *p) {
    p->unk36 = 0x4B;
    p->unk2C = 0;
    p->unk35 = 0;
}
