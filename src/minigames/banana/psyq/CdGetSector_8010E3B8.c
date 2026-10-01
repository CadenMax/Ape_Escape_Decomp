#include "ctx.h"

s32 CdGetSector_8010E3B8(void) {
    return CD_getsector_8010FA50() == 0;
}
