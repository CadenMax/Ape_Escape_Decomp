#include "ctx.h"

// Psy-Q LIBGPU sys.obj internal, same code as main's LIBGPU_SYS_1780: returns the 0xE5 draw-offset command word.
u32 LibGpu_get_ofs_80109D4C(u32 x, u32 y) {
    u32 a = (y & 0x7FF) << 11;
    u32 b = (x & 0x7FF) | 0xE5000000;
    return a | b;
}
