#include "ctx.h"
#include "libgpu.h"
#include "mini3_libgpu.h"

// Psy-Q LIBGPU sys.obj internal, same code as main's LIBGPU_SYS_179C: returns the 0xE2 texture-window command for a RECT (0 when NULL).
u32 LibGpu_get_tw_80109D68(RECT *tw) {
    u32 pt[4];

    if (tw != 0) {
        pt[0] = (u8)tw->x >> 3;
        pt[2] = (-tw->w & 0xFF) >> 3;
        pt[1] = (u8)tw->y >> 3;
        pt[3] = (-tw->h & 0xFF) >> 3;
        return 0xE2000000 | (pt[1] << 15) | (pt[0] << 10) | (pt[3] << 5) | pt[2];
    }

    return 0;
}
