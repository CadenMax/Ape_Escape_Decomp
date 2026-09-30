#include "ctx.h"

extern u8 D_80136100[];
extern u8 *D_800BCE24_primCursor;
extern s16 D_800BCE94_bufIdx;

void Boxing_ResetPrimBuffer_80104CD8(void) {
    D_800BCE24_primCursor = &D_80136100[D_800BCE94_bufIdx << 15];
}
