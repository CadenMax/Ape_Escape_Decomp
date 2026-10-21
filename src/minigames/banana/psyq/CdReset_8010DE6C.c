#include "ctx.h"

extern void CD_initintr_8010F6BC(void);
extern s32 CD_init(void);
extern s32 CD_initvol_8010F5CC(void);

s32 CdReset_8010DE6C(s32 mode) {
    if (mode == 2) {
        CD_initintr_8010F6BC();
        return 1;
    }

    if (CD_init() != 0) {
        return 0;
    }

    if (mode == 1) {
        if (CD_initvol_8010F5CC() != 0) {
            return 0;
        }
    }

    return 1;
}
