#include "ctx.h"

extern s16 D_8011644C_vramWidth;
extern s16 D_8011644E_vramHeight;

// Psy-Q LIBGPU sys.obj internal, same code as main's LIBGPU_SYS_16E8: returns the 0xE4 draw-area bottom-right command, clamped to the VRAM size.
u32 LibGpu_get_ce_80109CB4(s16 x, s16 y) {
    x = x < 0 ? 0 : (x > D_8011644C_vramWidth - 1 ? D_8011644C_vramWidth - 1 : x);
    y = y < 0 ? 0 : (y > D_8011644E_vramHeight - 1 ? D_8011644E_vramHeight - 1 : y);
    return 0xE4000000 | ((y & 0x3FF) << 10) | (x & 0x3FF);
}
