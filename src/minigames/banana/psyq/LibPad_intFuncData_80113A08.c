#include "ctx.h"

typedef struct {
    u8 pad0[0xC];
    s32 unkC;
    u8 pad10[0x36 - 0x10];
    u8 cmd;                             // pending command byte, 0 = plain read
    u8 pad37[0x3C - 0x37];
    u8 *rxRaw;                          // raw received bytes (D_8011CB10_rxrawdata[port])
    u8 pad40[4];
    u8 rxCount;                         // bytes received this exchange (0xFF = none yet)
    u8 pad45[0xF0 - 0x45];
} Port;

extern s32 (*D_80118C0C_padFuncCurrLimit)();
extern s32 D_80118C4C_padModeMtap;
extern s32 D_80118C78_sioBytesLeft;
extern s32 D_80118C40_padSioChan;
extern s32 D_80118C58_padFixResult[];
extern Port *D_80118C34_padPorts;
extern s32 (*D_80118C20_padFuncRecvAuto)();
extern s32 (*D_80118C24_padFuncClrCmdNo)();
extern s32 (*D_80118C08_padFuncGetTxd)(Port *, s32);
extern void (*D_80118C00_padFuncNextPort)(s32);
extern u8 *D_80118C7C_sioData;
extern s32 LibPad_padSioRW2_80112B34(Port *, s32);
extern s32 LibPad_padSioRW_8011295C(Port *, s32);
extern void setRC2wait(s32);
extern s32 _padClrIntSio0(void);
extern void LibPad_padWaitRXready_80112DF8(void);

// Psy-Q LIBPAD padif.obj internal, a variant of main's LIBPAD_PADIF_290 (0.85 op match; 223 vs 229 instructions): the per-port read state machine.
s32 LibPad_intFuncData_80113A08(Port *p) {
    s32 flag;
    s32 i;
    s32 r;
    s32 idx;
    s32 *st;
    s32 addr;
    s32 t;
    s32 *tb;

    D_80118C0C_padFuncCurrLimit(p);
    flag = 0;

    if (D_80118C4C_padModeMtap != 0 && (t = *p->rxRaw, (t >> 4) == 8)) {
        flag = p->cmd == 0;
    }

    if (flag) {
        for (i = -1; i < 4; i++) {
            if (--D_80118C78_sioBytesLeft <= 0) {
                break;
            }

            if (i >= 0) {
                D_80118C0C_padFuncCurrLimit(p->unkC + i * 0xF0);
            }

            r = LibPad_padSioRW2_80112B34(p, (u8)D_80118C08_padFuncGetTxd(p, 1));
            if (r < 0) {
                return r;
            }

            setRC2wait(0x3C);

            if (!_padClrIntSio0()) {
                return -3;
            }
        }
    }

    idx = D_80118C40_padSioChan == 0;

    if (D_80118C78_sioBytesLeft >= 2) {
        tb = D_80118C58_padFixResult;
        st = &tb[idx];

        while (1) {
            if (*st < 0) {
                // goto out leaves both loops; a break plus a test after the loop adds a compare; needed for the byte match
                goto out;
            }

            if (*st > 0) {
                addr = D_80118C34_padPorts[idx].unkC + *st * 0xF0 - 0xF0;
                D_80118C20_padFuncRecvAuto(addr);
            }

            switch (*st) {
            case 4:
                *st = 3;
                break;
            case 3:
                D_80118C20_padFuncRecvAuto(addr - 0xF0);
                *st = 1;
                break;
            case 0:
            case 1:
                addr = (s32)&D_80118C34_padPorts[idx];
                D_80118C20_padFuncRecvAuto(addr);
                D_80118C24_padFuncClrCmdNo(addr);
                *st = -1;
                break;
            }

            r = LibPad_padSioRW_8011295C(p, (u8)D_80118C08_padFuncGetTxd(p, flag));
            if (r < 0) {
                return r;
            }

            setRC2wait(0x3C);

            if (!_padClrIntSio0()) {
                return -3;
            }

            if (--D_80118C78_sioBytesLeft < 2) {
                break;
            }
        }
    }
out:
    while (--D_80118C78_sioBytesLeft > 0) {
        r = LibPad_padSioRW_8011295C(p, (u8)D_80118C08_padFuncGetTxd(p, flag));
        if (r < 0) {
            return r;
        }

        setRC2wait(0x3C);

        if (!_padClrIntSio0()) {
            return -3;
        }
    }

    do { do { do { do { do { do { 
    LibPad_padWaitRXready_80112DF8();
    p->rxRaw[p->rxCount++] = *D_80118C7C_sioData;
    } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); 

    D_80118C00_padFuncNextPort(0);
    return 0;
}
