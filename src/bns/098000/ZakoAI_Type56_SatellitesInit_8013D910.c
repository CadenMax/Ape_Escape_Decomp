#include "ctx.h"

typedef struct Thing {
    u8 pad0[0x44];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    u8 pad4C[0x66 - 0x4C];
    s16 unk66;
    u8 pad68[0x70 - 0x68];
    s8 unk70;
    s8 unk71;
    s8 unk72;
    s8 unk73;
    s32 unk74;
    u8 pad78[0x7A - 0x78];
    s8 unk7A;
    u8 pad7B[0x7D - 0x7B];
    s8 unk7D;
    s8 unk7E;
    u8 pad7F[0x84 - 0x7F];
} Thing;

extern Thing D_80140A60_satellites[];

extern void Zako_LoadModel_80052058(Thing *, s32);
extern s32 Zako_LoadAnims_800520C8(Thing *, s32);
extern void ZakoAI_Type56_SatelliteSetAnim_8013D8F0(Thing *, s32);

void ZakoAI_Type56_SatellitesInit_8013D910(void) {
    s32 i;
    s32 val;

    for (i = 4; i >= 0; i--) {
        switch (i % 3) {
        case 0:
            val = 0x5F;
            break;
        case 1:
            val = 0x61;
            break;
        case 2:
            val = 0x63;
            break;
        }
        Zako_LoadModel_80052058(&D_80140A60_satellites[i], val);
        D_80140A60_satellites[i].unk74 = Zako_LoadAnims_800520C8(&D_80140A60_satellites[i], 0x5F);
        D_80140A60_satellites[i].unk44 = 0x50;
        D_80140A60_satellites[i].unk46 = 0x82;
        D_80140A60_satellites[i].unk66 = 3;
        D_80140A60_satellites[i].unk4A = -0x7EFD;
        D_80140A60_satellites[i].unk48 = 1;
        D_80140A60_satellites[i].unk70 = i;
        D_80140A60_satellites[i].unk73 = 0;
        D_80140A60_satellites[i].unk72 = 1;
        D_80140A60_satellites[i].unk7A = 0;
        D_80140A60_satellites[i].unk7D = i * 0x33;
        D_80140A60_satellites[i].unk7E = -1;
        ZakoAI_Type56_SatelliteSetAnim_8013D8F0(&D_80140A60_satellites[i], 0);
    }
}
