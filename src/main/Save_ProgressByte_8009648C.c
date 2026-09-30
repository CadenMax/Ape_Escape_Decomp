#include "ctx.h"

extern u8 D_800DFE98_progressBytes[];

// Progress byte `arg0` of the save (D_800DFE98_progressBytes + n). Story checks compare values:
// e.g. the Jungle River cutscene plays until byte 0xB reaches 5.
u32 Save_ProgressByte_8009648C(u32 arg0) {
    u32 shift = arg0 & 3;
    u32 base = (u32)D_800DFE98_progressBytes;
    return (*(volatile u32 *)(base + (arg0 & 0x3FFFC)) >> (shift * 8)) & 0xFF;
}
