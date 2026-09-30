#include "ctx.h"

typedef struct Unk8013E730 {
    u8 unk00[0x73];
    u8 unk73;
    u8 unk74[0x10];
} Unk8013E730;

extern s32 D_80140CF4_satelliteCount;
extern Unk8013E730 D_80140A60_satellites[];

extern void ZakoAI_Type56_SatelliteExplode_8013E3B8(Unk8013E730 *);

void ZakoAI_Type56_SatellitesExplodeAll_8013E730(void) {
    s32 i;

    for (i = D_80140CF4_satelliteCount - 1; i >= 0; i--) {
        if (D_80140A60_satellites[i].unk73 != 0) {
            ZakoAI_Type56_SatelliteExplode_8013E3B8(&D_80140A60_satellites[i]);
        }
    }
}
