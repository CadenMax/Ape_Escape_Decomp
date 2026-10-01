#include "ctx.h"

extern u8 D_80117700_cdStatus;

u8 CdStatus_8010DE30(void) {
    return D_80117700_cdStatus;
}
