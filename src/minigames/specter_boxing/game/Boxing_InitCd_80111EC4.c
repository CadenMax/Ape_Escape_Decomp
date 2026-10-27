#include "ctx.h"
#include "libcd.h"
#include "boxing.h"

void Boxing_InitCd_80111EC4(void) {
    CdInit();
    CdSetDebug(0);
    D_8016A250_packToc = 0;
}
