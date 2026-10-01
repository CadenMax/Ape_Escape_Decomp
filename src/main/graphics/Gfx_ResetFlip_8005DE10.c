#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct800B9880;

extern Struct800B9880 D_800B9880_vsyncFlip;

void Gfx_ResetFlip_8005DE10(void) {
    D_800B9880_vsyncFlip.unk2 = 0;
    D_800B9880_vsyncFlip.unk0 = 0;
}
