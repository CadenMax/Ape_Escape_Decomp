#include "ctx.h"

typedef struct {
    u8 pad0[0xC];
    s32 unkC;
    u8 pad10[0x2C - 0x10];
    s32 cmdData;                        // command data
    u8 pad30[0x35 - 0x30];
    u8 cmdLen;                          // command data length
    u8 cmd;                             // pending command byte, 0 = plain read
    u8 pad37[0x3C - 0x37];
    u8 *rxRaw;                          // raw received bytes (D_8011CB10_rxrawdata[port])
} Port;

extern s32 (*D_80118C18_padFuncSendAuto)();
extern s32 D_80118C80_sendAuto;
extern s32 D_80118C40_padSioChan;
extern s32 D_80118C50_padChanStart;
extern s32 D_80118C3C_padGunExec;
extern void (*D_80118C30_padFuncGetGunPos)(void);
extern void (*D_80118C2C_padFuncSetGunPort)(void);
extern s32 D_80118C4C_padModeMtap;
extern s32 D_80118C78_sioBytesLeft;
extern s32 (*D_80118C08_padFuncGetTxd)(Port *, s32);
extern s32 LibPad_padSioRW_8011295C(Port *, s32);
extern s32 LibPad_padSioRW2_80112B34(Port *, s32);

// Psy-Q LIBPAD padif.obj, main's LIBPAD_PADIF_1CC slot: one _padSioRW2 exchange, -9 on a bad reply.
s32 LibPad_intFuncAck_8011397C(Port *p) {
    s32 r;
    s32 a;

    a = 0;

    if ((*p->rxRaw >> 4) == 8) {
        a = p->cmd == 0;
    }

    r = LibPad_padSioRW2_80112B34(p, (u8)D_80118C08_padFuncGetTxd(p, a));
    if (r == 0x5A || r == 0 || r < 0) {
        return r;
    }

    return -9;
}
