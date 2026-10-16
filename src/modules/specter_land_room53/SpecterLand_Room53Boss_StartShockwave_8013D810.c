#include "ctx.h"
#include "room53boss.h"

typedef struct Blk8 {
    char b[8];
} Blk8;

extern Room53BossShockwave D_80140900_shockwave;

// ZakoAI_Type47_80054810 case 0x1B also calls an 0x8013D810; that is level 27 (bns.09C000), not this module.
void SpecterLand_Room53Boss_StartShockwave_8013D810(Blk8 *pos) {
    if (D_80140900_shockwave.state == 0) {
        D_80140900_shockwave.state = 1;
        D_80140900_shockwave.timer = 0x32;
        *(Blk8 *)&D_80140900_shockwave.pos = *pos;
    }
}
