#include "ctx.h"
#include "mini3_libcd.h"

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
int D_8011770C_cdLastPos = 2;

void *CdLastPos_8010DE60(void) {
    return &D_8011770C_cdLastPos;
}
