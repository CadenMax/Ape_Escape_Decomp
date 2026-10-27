#include "ctx.h"
#include "mini3_libcd.h"

// Data only this file uses. It lives in the image's disassembly: the game's data is not decompiled yet.
extern int D_8011770C_cdLastPos;

void *CdLastPos_8010DE60(void) {
    return &D_8011770C_cdLastPos;
}
