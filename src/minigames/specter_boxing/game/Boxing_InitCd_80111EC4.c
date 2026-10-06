#include "ctx.h"

extern void CdInit(void);
extern void CdSetDebug(int);
extern s32 D_8016A250_packToc;

void Boxing_InitCd_80111EC4(void) {
    CdInit();
    CdSetDebug(0);
    D_8016A250_packToc = 0;
}
