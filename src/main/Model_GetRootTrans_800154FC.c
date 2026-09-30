#include "ctx.h"

typedef struct {
    u8 data[8];
} Unaligned8;

void Model_GetRootTrans_800154FC(u8 *arg0, Unaligned8 *arg1) {
    *arg1 = *(Unaligned8 *)(arg0 + 0x1C);
}
