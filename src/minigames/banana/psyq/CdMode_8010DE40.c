#include "ctx.h"
#include "mini3_libcd.h"

extern u8 D_80117710_cdMode;
extern u8 D_80117711_cdLastCom;

u8 CdMode_8010DE40(void) {
    return D_80117710_cdMode;
}

// libcd CdLastCom
u8 CdLastCom_8010DE50(void) {
    return D_80117711_cdLastCom;
}
