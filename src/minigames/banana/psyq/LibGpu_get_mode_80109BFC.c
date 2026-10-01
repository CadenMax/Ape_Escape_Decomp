#include "ctx.h"

// Psy-Q LIBGPU sys.obj internal, same code as main's LIBGPU_SYS_1630: returns the 0xE1 draw-mode command word (dfe, dtd, tpage).
u32 LibGpu_get_mode_80109BFC(s32 dfe, s32 dtd, s32 tpage) {
    return 0xE1000000 | (dtd ? 0x200 : 0) | (dfe ? 0x400 : 0) | (tpage & 0x9FF);
}
