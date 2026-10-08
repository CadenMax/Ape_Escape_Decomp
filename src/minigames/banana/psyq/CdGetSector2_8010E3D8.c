#include "ctx.h"

// libcd CdGetSector2(void *madr, int size); both pass through a0/a1 to CD_getsector2
s32 CdGetSector2_8010E3D8(void) {
    return CD_getsector2_8010FB50() == 0;
}
