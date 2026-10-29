#include "ctx.h"
#include "mini3_libcd.h"

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
extern u8 D_80117710_cdMode;

u8 CdMode_8010DE40(void) {
    return D_80117710_cdMode;
}

// libcd CdLastCom
u8 CdLastCom_8010DE50(void) {
    return D_80117711_cdLastCom;
}
