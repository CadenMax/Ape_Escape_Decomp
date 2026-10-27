// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_DMACallback
#include "ctx.h"
#include "mini3_libcd.h"

// Declared as unprototyped (no argument conversions) (mini3_libgpu.h declares `void DMACallback(s32, void (*)(void))`):
// the shipped code in this file needs it.
extern void DMACallback();

void CdDataCallback_8010E3F8(s32 cb) {
    DMACallback(3, cb);
}
