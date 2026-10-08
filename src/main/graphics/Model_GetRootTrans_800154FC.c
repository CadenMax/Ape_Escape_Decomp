#include "ctx.h"

typedef struct {
    u8 data[8];
} Unaligned8;

// Copies the 8 bytes at +0x1C: the x/y/z translation of bone 1 (poseMats[1]) that Model_PoseBones stores there, plus pad.
void Model_GetRootTrans_800154FC(u8 *mdl, Unaligned8 *out) {
    *out = *(Unaligned8 *)(mdl + 0x1C);
}
