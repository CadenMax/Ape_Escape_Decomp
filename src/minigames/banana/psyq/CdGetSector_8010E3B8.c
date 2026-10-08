#include "ctx.h"

// libcd CdGetSector(void *madr, int size); both pass through a0/a1 to CD_getsector
s32 CdGetSector_8010E3B8(void) {
    return CD_getsector_8010FA50() == 0;
}
