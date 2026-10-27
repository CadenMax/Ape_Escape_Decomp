#include "ctx.h"
#include "mini3_libcd.h"

// Data only this file uses. It lives in the image's disassembly: the game's data is not decompiled yet.
extern u8 D_80117710_cdMode;

u8 CdMode_8010DE40(void) {
    return D_80117710_cdMode;
}

// libcd CdLastCom
u8 CdLastCom_8010DE50(void) {
    return D_80117711_cdLastCom;
}
