// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_8014B7A0_boxerModelBufs
#include "ctx.h"
#include "boxing.h"

// Declared as `u8 D_8014B7A0_boxerModelBufs` (boxing.h declares `u8 D_8014B7A0_boxerModelBufs[][0x7400]`): the shipped
// code in this file needs it.
extern u8 D_8014B7A0_boxerModelBufs;

// Data only this file uses. It lives in the image's disassembly: the game's data is not decompiled yet.
extern u8 D_80100030_bxheadName;

// Loads BXHEAD.BIN (D_80100030_bxheadName) into the boxer model buffers, reused for it;
// Boxing_SelectBoxer decompresses its carousel entries from there.
void Boxing_LoadHeads_80110464(void) {
    Boxing_LoadFile_801112FC((char *)&D_80100030_bxheadName, &D_8014B7A0_boxerModelBufs);
}
