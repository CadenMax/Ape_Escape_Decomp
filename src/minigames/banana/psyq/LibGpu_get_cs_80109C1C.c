#include "ctx.h"

extern s16 D_8011644C_vramWidth;
extern s16 D_8011644E_vramHeight;

// Psy-Q LIBGPU sys.obj internal, same code as main's LIBGPU_SYS_1650: returns the 0xE3 draw-area top-left command, clamped to the VRAM size.
u32 LibGpu_get_cs_80109C1C(s16 x, s16 y) {
    x = (x < 0) ? 0 : ((x > D_8011644C_vramWidth - 1) ? D_8011644C_vramWidth - 1 : x);
    y = (y < 0) ? 0 : ((y > D_8011644E_vramHeight - 1) ? D_8011644E_vramHeight - 1 : y);
    return 0xE3000000 | ((y & 0x3FF) << 10) | (x & 0x3FF);
}
