#include "ctx.h"

extern s32 D_801452A0;
extern volatile s32 D_801450F8;
extern s32 D_8014510C;
extern u8 D_80145201;

// Psy-Q LIBMCX (MCXMAIN) McxSync; SDK code, see psyq_link.bns.json.
s32 McxSync_8014239C(s32 mode, s32 *cmd, s32 *result) {
    if (D_801452A0 == 0 || D_801450F8 == 1) {
        if (cmd != 0) {
            *cmd = 0;
        }
        if (result != 0) {
            *result = 0;
        }
        return -1;
    }
    if (mode == 0) {
        while (D_801450F8 < 5) {
        }
    }
    *cmd = D_801452A0;
    if (result != 0) {
        switch (D_801450F8) {
        case 2:
        case 4:
            *result = 0;
            return 0;
        case 0x11:
            if (D_8014510C == 1) {
                *result = 1;
            } else {
                *result = 2;
            }
            break;
        case 0x21:
            *result = 2;
            break;
        default:
            if (D_80145201 == 8) {
                *result = 3;
            } else {
                *result = 0;
            }
            break;
        }
    } else if (D_801450F8 == 2 || D_801450F8 == 4) {
        return 0;
    }
    D_801452A0 = 0;
    return 1;
}
