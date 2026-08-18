#include "ctx.h"

u32 func_80109BFC(s32 dfe, s32 dtd, s32 tpage) {
    return 0xE1000000 | (dtd ? 0x200 : 0) | (dfe ? 0x400 : 0) | (tpage & 0x9FF);
}
