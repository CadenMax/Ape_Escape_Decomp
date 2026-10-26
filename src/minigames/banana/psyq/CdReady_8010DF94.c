#include "ctx.h"
#include "mini3_libcd.h"

extern s32 CD_ready(s32 mode, u8 *result);

// libcd CdReady(int mode, u_char *result) returns CD_ready(mode, result)
s32 CdReady_8010DF94(s32 mode, u8 *result) {
    return CD_ready(mode, result);
}
