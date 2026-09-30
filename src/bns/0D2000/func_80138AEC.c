#include "ctx.h"
extern s16 D_801391B6, D_801391B8, D_801391A8, D_801391B2, D_801391B0;
extern void func_80138C44(void);
extern void Cd_Manage_800125B8(void);
extern void Cd_Sync_8001256C(s32);
extern void func_80138D7C(void);
s32 func_80138AEC(void) {
    switch (D_801391B6) {
    case 0:
    case 3:
        func_80138C44();
        if (--D_801391B8 < 0) {
            D_801391B6=1;
            D_801391B8=0;
        }
        break;
    case 2:
        func_80138C44();
        if (++D_801391B8 > 30) {
            D_801391B6=1;
            D_801391B8=0;
            return -1;
        }
        break;
    case 4:
        Cd_Manage_800125B8();
        func_80138C44();
        if (++D_801391B8 > 15) {
            if (D_801391A8 == 2) D_801391B0=D_801391B2;
            D_801391A8=2;
            Cd_Sync_8001256C(0);
            func_80138D7C();
            D_801391B6=3;
            D_801391B8=15;
            return 0;
        }
        break;
    case 1: break;
    }
    return 0;
}
