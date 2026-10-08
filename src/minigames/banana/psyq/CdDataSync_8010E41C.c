#include "ctx.h"

// libcd CdDataSync(int mode) returns CD_datasync(mode); mode and the result pass through a0/v0
void CdDataSync_8010E41C(void) {
    CD_datasync();
}
