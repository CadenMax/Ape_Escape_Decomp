#include "ctx.h"

extern s32 D_801452A0;
extern volatile s32 D_801450F8;
extern s32 D_8014510C;
extern u8 D_80145201;

// Psy-Q LIBMCX (MCXMAIN) McxSync; SDK code, see psyq_link.bns.json.
s32 McxSync_8014239C(s32 arg0, s32 *arg1, s32 *arg2) {
    if (D_801452A0 == 0 || D_801450F8 == 1) {
        if (arg1 != 0) {
            *arg1 = 0;
        }
        if (arg2 != 0) {
            *arg2 = 0;
        }
        return -1;
    }
    if (arg0 == 0) {
        while (D_801450F8 < 5) {
        }
    }
    *arg1 = D_801452A0;
    if (arg2 != 0) {
        switch (D_801450F8) {
        case 2:
        case 4:
            *arg2 = 0;
            return 0;
        case 0x11:
            if (D_8014510C == 1) {
                *arg2 = 1;
            } else {
                *arg2 = 2;
            }
            break;
        case 0x21:
            *arg2 = 2;
            break;
        default:
            if (D_80145201 == 8) {
                *arg2 = 3;
            } else {
                *arg2 = 0;
            }
            break;
        }
    } else if (D_801450F8 == 2 || D_801450F8 == 4) {
        return 0;
    }
    D_801452A0 = 0;
    return 1;
}
