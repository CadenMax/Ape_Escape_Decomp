#include "ctx.h"

extern u8 D_800DFE98_progressBytes[];

// Progress byte `idx` of the save (D_800DFE98_progressBytes + idx). Story checks compare values:
// e.g. the Jungle River cutscene plays until byte 0xB reaches 5.
u32 Save_ProgressByte_8009648C(u32 idx) {
    u32 shift = idx & 3;
    u32 base = (u32)D_800DFE98_progressBytes;
    return (*(volatile u32 *)(base + (idx & 0x3FFFC)) >> (shift * 8)) & 0xFF;
}
