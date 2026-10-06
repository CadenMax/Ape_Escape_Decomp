#include "ctx.h"

extern u8 D_80136100_primBufs[];
extern u8 *D_80135D28_primCursor;
extern s16 D_80135D98_bufIdx;

void Boxing_ResetPrimBuffer_80104CD8(void) {
    D_80135D28_primCursor = &D_80136100_primBufs[D_80135D98_bufIdx << 15];
}
