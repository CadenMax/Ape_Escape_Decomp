#include "ctx.h"

typedef struct Pad {
    u8 pad0[0xC];
    s32 unkC;                           // base of further 0xF0-byte port blocks (unkC + n * 0xF0 goes to the send/receive steps); 0 here; multitap use unverified
    struct Pad *unk10;                  // set to the port block's own address here; PadGetState compares it with the block
    u8 pad14[0x30 - 0x14];
    u8 *recvBuf;                        // caller receive buffer (PadInitDirect argument)
    u8 pad34[0x3C - 0x34];
    u8 *rxRaw;                          // raw received bytes (D_8011CB10_rxrawdata[port])
    u8 *txRaw;                          // raw sent bytes (D_8011CB58_txrawdata[port])
    u8 pad44[0x5D - 0x44];
    u8 actAlign[6];                     // actuator alignment table, 6 bytes, 0xFF = unused
    u8 pad63[0xF0 - 0x63];
} Pad;

extern s32 D_80118C38_padIntExec;
extern s32 D_80118C4C_padModeMtap;
extern void *D_80118C00_padFuncNextPort;
extern void *D_80118C04_padFuncClrInfo;
extern void *D_80118C08_padFuncGetTxd;
extern void *D_80118C0C_padFuncCurrLimit;
extern void *D_80118C10_padFuncPtr2Port;
extern void *D_80118C14_padFuncPort2Info;
extern void *D_80118C24_padFuncClrCmdNo;
extern Pad *D_80118C34_padPorts;
extern Pad D_8011CBA0_padPortBufs[];
extern u8 D_8011CB10_rxrawdata[][0x23];
extern u8 D_8011CB58_txrawdata[][0x23];
extern void LibPad_padInitDirSeq_801143E4(void);
extern void bzero(void *, s32);
extern void LibPad_padSetVsyncParam_8011235C(void);
extern s32 func_80113F4C();
extern s32 LibPad_clrInfo_80113EE4();
extern s32 LibPad_getTxByte_80114050();
extern s32 func_8011410C();
extern s32 LibPad_ptr2Port_80114388();
extern u8 *LibPad_port2PadInfo_801143C0(s32 port);
extern s32 LibPad_dirClrCmdNo_80114040();

void PadInitDirect_80113D84(u8 *buf0, u8 *buf1) {
    Pad *p;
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
