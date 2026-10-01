#include "ctx.h"

typedef struct {
    u8 data[8];
} Unaligned8;

void Model_GetRootTrans_800154FC(u8 *mdl, Unaligned8 *out) {
    *out = *(Unaligned8 *)(mdl + 0x1C);
}
