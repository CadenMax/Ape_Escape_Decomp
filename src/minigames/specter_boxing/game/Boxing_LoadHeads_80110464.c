#include "ctx.h"
#include "boxing.h"

extern u8 D_80100030_bxheadName;
extern u8 D_8014B7A0_boxerModelBufs;

// Loads BXHEAD.BIN (D_80100030_bxheadName) into the boxer model buffers, reused for it;
// Boxing_SelectBoxer decompresses its carousel entries from there.
void Boxing_LoadHeads_80110464(void) {
    Boxing_LoadFile_801112FC((char *)&D_80100030_bxheadName, &D_8014B7A0_boxerModelBufs);
}
