#include "ctx.h"
#include "mini3_libgpu.h"

// Psy-Q LIBGPU sys.obj internal, same code as main's LIBGPU_SYS_2F08: byte memset used by the GPU reset.
void LibGpu_memset_8010B4D4(s8 *dst, s8 val, s32 n) {
    s32 left;
    s8 *p;

    p = dst;
    left = n - 1;

    if (n != 0) {
        do {
            *p = val;
            left -= 1;
            p += 1;
        } while (left != -1);
    }
}
