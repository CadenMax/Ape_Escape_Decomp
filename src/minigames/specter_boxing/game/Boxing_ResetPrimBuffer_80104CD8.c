// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_80135D28_primCursor
#include "ctx.h"
#include "mini2_sprt.h"
#include "boxing.h"

// Declared as `u8 *D_80135D28_primCursor` (mini2_sprt.h declares `Sprt *D_80135D28_primCursor`): the shipped code in
// this file needs it.
extern u8 *D_80135D28_primCursor;

// Data only this file uses. It lives in the image's disassembly: the game's data is not decompiled yet.
extern u8 D_80136100_primBufs[];

void Boxing_ResetPrimBuffer_80104CD8(void) {
    D_80135D28_primCursor = &D_80136100_primBufs[D_80135D98_bufIdx << 15];
}
