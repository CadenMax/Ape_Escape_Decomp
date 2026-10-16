#include "ctx.h"

extern s32 D_80142504_rc2Start;
extern s32 D_80142508_rc2Wait;

// Psy-Q LIBMCX symbol: _mcxSetRC2wait
void McxSetRC2wait_80142144(s32 wait) {
    D_80142508_rc2Wait = wait;
    D_80142504_rc2Start = *(volatile u16 *)0x1F801120;
}
