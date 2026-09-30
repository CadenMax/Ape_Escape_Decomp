#include "ctx.h"

extern void CD_initintr_8010F6BC(void);
extern s32 func_8010F708(void);
extern s32 CD_initvol_8010F5CC(void);

s32 CdReset_8010DE6C(s32 arg0) {
    if (arg0 == 2) {
        CD_initintr_8010F6BC();
        return 1;
    }
    if (func_8010F708() != 0) {
        return 0;
    }
    if (arg0 == 1) {
        if (CD_initvol_8010F5CC() != 0) {
            return 0;
        }
    }
    return 1;
}
