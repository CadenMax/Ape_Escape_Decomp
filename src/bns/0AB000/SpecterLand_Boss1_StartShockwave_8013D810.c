#include "ctx.h"

typedef struct Blk8 {
    char b[8];
} Blk8;

typedef struct Thing {
    Blk8 unk0;
    char pad8[0x3C];
    u8 unk44;
    u8 pad45;
    s16 unk46;
} Thing;

extern Thing D_80140900_shockwave;

// // ZakoAI_Type47_80054810 case 0x1B also calls an 0x8013D810; that is level 27 (bns.09C000), not this module.
void SpecterLand_Boss1_StartShockwave_8013D810(Blk8 *arg0) {
    if (D_80140900_shockwave.unk44 == 0) {
        D_80140900_shockwave.unk44 = 1;
        D_80140900_shockwave.unk46 = 0x32;
        D_80140900_shockwave.unk0 = *arg0;
    }
}
