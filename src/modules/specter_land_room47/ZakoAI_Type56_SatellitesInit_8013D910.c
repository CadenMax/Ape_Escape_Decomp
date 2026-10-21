#include "ctx.h"
#include "amusec1boss.h"

extern Type56Satellite D_80140A60_satellites[];

extern void Zako_SetTypeModel_80052058(Type56Satellite *, s32);
extern s32 Zako_GetAnimTable_800520C8(Type56Satellite *, s32);
extern void ZakoAI_Type56_SatelliteSetAnim_8013D8F0(Type56Satellite *, s32);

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

        Zako_SetTypeModel_80052058(&D_80140A60_satellites[i], val);
        D_80140A60_satellites[i].anims = (Type56AnimRange *)Zako_GetAnimTable_800520C8(&D_80140A60_satellites[i], 0x5F);
        D_80140A60_satellites[i].radius = 0x50;
        D_80140A60_satellites[i].height = 0x82;
        D_80140A60_satellites[i].dir.pad = 3;
        D_80140A60_satellites[i].collFlags = -0x7EFD;
        D_80140A60_satellites[i].attack = 1;
        D_80140A60_satellites[i].id = i;
        D_80140A60_satellites[i].size = 0;
        D_80140A60_satellites[i].state = 1;
        D_80140A60_satellites[i].hasColl = 0;
        D_80140A60_satellites[i].timer = i * 0x33;
        D_80140A60_satellites[i].loopSE = -1;
        ZakoAI_Type56_SatelliteSetAnim_8013D8F0(&D_80140A60_satellites[i], 0);
    }
}
