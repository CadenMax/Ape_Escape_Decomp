#include "ctx.h"
#include "boxer.h"

extern Boxer D_80146380_boxers[];

void Boxing_RefillHealth_8010A234(void) {
    D_80146380_boxers[1].maxHealth = 0x4000;
    D_80146380_boxers[1].health = 0x4000;
    D_80146380_boxers[0].maxHealth = 0x4000;
    D_80146380_boxers[0].health = 0x4000;
}
