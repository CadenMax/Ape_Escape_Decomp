#include "ctx.h"

extern s32 D_801452A0_mcxFuncNo;
extern volatile s32 D_801450F8_mcxStat;
extern s32 D_8014510C_mcxTxLen;
extern u8 D_80145201_mcxRxBuf1;

// Psy-Q LIBMCX (MCXMAIN) McxSync; SDK code, see psyq_link.bns.json.
s32 McxSync_8014239C(s32 mode, s32 *cmd, s32 *result) {
    if (D_801452A0_mcxFuncNo == 0 || D_801450F8_mcxStat == 1) {
        if (cmd != 0) {
            *cmd = 0;
        }

        if (result != 0) {
            *result = 0;
        }

        return -1;
    }

    if (mode == 0) {
        while (D_801450F8_mcxStat < 5) {
        }
    }

    *cmd = D_801452A0_mcxFuncNo;

    if (result != 0) {
        switch (D_801450F8_mcxStat) {
        case 2:
        case 4:
            *result = 0;
            return 0;
        case 0x11:
            if (D_8014510C_mcxTxLen == 1) {
                *result = 1;
            } else {
                *result = 2;
            }
            break;
        case 0x21:
            *result = 2;
            break;
        default:
            if (D_80145201_mcxRxBuf1 == 8) {
                *result = 3;
            } else {
                *result = 0;
            }
            break;
        }
    } else if (D_801450F8_mcxStat == 2 || D_801450F8_mcxStat == 4) {
        return 0;
    }

    D_801452A0_mcxFuncNo = 0;
    return 1;
}
