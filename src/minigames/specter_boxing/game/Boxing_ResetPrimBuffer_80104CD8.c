// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_80135D28_primCursor
#include "ctx.h"
#include "mini2_sprt.h"
#include "boxing.h"

// Declared as `u8 *D_80135D28_primCursor` (mini2_sprt.h declares `SPRT *D_80135D28_primCursor`): the shipped code in
// this file needs it.
u8 *D_80135D28_primCursor = 0;

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
// two 0x8000-byte primitive buffers, one per draw buffer (D_80135D98_bufIdx << 15)
u8 D_80136100_primBufs[0x10000];

void Boxing_ResetPrimBuffer_80104CD8(void) {
    D_80135D28_primCursor = &D_80136100_primBufs[D_80135D98_bufIdx << 15];
}
