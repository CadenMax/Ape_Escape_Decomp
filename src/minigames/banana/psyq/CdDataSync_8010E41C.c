#include "ctx.h"
#include "mini3_libcd.h"

extern s32 CD_datasync(s32 mode);

// libcd CdDataSync(int mode) returns CD_datasync(mode)
s32 CdDataSync_8010E41C(s32 mode) {
    return CD_datasync(mode);
}
