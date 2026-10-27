// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_bzero
#define DECLARES_D_80118C00_padFuncNextPort
#define DECLARES_D_80118C08_padFuncGetTxd
#define DECLARES_D_80118C14_padFuncPort2Info
#include "ctx.h"
#include "mini3_libpad.h"

// Declared as returning void and taking argument 1 as void * (Sony's declaration in libc.h: void *bzero(u8 *, int)):
// the shipped code in this file needs it.
extern void bzero(void *, s32);

// Declared as `void *D_80118C00_padFuncNextPort` (mini3_libpad.h declares `void (*D_80118C00_padFuncNextPort)(s32)`):
// the shipped code in this file needs it.
extern void *D_80118C00_padFuncNextPort;

// Declared as `void *D_80118C08_padFuncGetTxd` (mini3_libpad.h declares `s32 (*D_80118C08_padFuncGetTxd)(PadPort *,
// s32)`): the shipped code in this file needs it.
extern void *D_80118C08_padFuncGetTxd;

// Declared as `void *D_80118C14_padFuncPort2Info` (mini3_libpad.h declares `PadPort
// *(*D_80118C14_padFuncPort2Info)()`): the shipped code in this file needs it.
extern void *D_80118C14_padFuncPort2Info;

// Data only this file uses. It lives in the image's disassembly: the game's data is not decompiled yet.
extern void *D_80118C10_padFuncPtr2Port;
extern u8 D_8011CB10_rxrawdata[][0x23];
extern u8 D_8011CB58_txrawdata[][0x23];

extern s32 func_80113F4C();
extern s32 func_8011410C();

void PadInitDirect_80113D84(u8 *buf0, u8 *buf1) {
    PadPort *p;
    s32 i;
    s32 j;
    u8 *q;

    D_80118C38_padIntExec = 0;
    D_80118C4C_padModeMtap = 0;
    LibPad_padInitDirSeq_801143E4();
    D_80118C34_padPorts = D_8011CBA0_padPortBufs;
    D_80118C00_padFuncNextPort = func_80113F4C;
    D_80118C04_padFuncClrInfo = LibPad_clrInfo_80113EE4;
    D_80118C08_padFuncGetTxd = LibPad_getTxByte_80114050;
    D_80118C0C_padFuncCurrLimit = func_8011410C;
    D_80118C10_padFuncPtr2Port = LibPad_ptr2Port_80114388;
    D_80118C14_padFuncPort2Info = LibPad_port2PadInfo_801143C0;
    D_80118C24_padFuncClrCmdNo = LibPad_dirClrCmdNo_80114040;
    bzero(D_8011CBA0_padPortBufs, 0x1E0);
    D_8011CBA0_padPortBufs[0].recvBuf = buf0;
    D_8011CBA0_padPortBufs[1].recvBuf = buf1;
    p = D_8011CBA0_padPortBufs;
    for (i = 0; i < 2; i++, p++) {
        p->unkC = 0;
        p->unk10 = p;
        p->recvBuf[0] = 0xFF;
        p->recvBuf[1] = 0;
        p->rxRaw = D_8011CB10_rxrawdata[i];
        p->txRaw = D_8011CB58_txrawdata[i];
        q = p->actAlign;

        for (j = 0; j < 6; j++) {
            *q++ = 0xFF;
        }
    }

    LibPad_padSetVsyncParam_8011235C();
    D_80118C38_padIntExec = 1;
}
