#include "ctx.h"

// Psy-Q LIBGPU sys.obj internal, same code as main's LIBGPU_SYS_1780: returns the 0xE5 draw-offset command word.
u32 func_80109D4C(u32 arg0, u32 arg1) {
    u32 a = (arg1 & 0x7FF) << 11;
    u32 b = (arg0 & 0x7FF) | 0xE5000000;
    return a | b;
}
