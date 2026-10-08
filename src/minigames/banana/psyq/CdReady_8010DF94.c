#include "ctx.h"

// libcd CdReady(int mode, u_char *result) returns CD_ready(mode, result); args and result pass through
void CdReady_8010DF94(void) {
    CD_ready();
}
