#include "ctx.h"
#include "skiracer.h"
#include "ski.h"

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
s32 D_8014036C_camPitchP2 = 0;
s32 D_80140288_attractFirstRun = 1;
// set -1 here; nothing reads it
s16 D_8014048E = 0;

// Data other files use too (declared in their headers), defined in the file that owns it.
s32 D_80140368_camPitch = 0;
s32 D_80140448_camHeading[2] = { 0 };
s16 D_8014048C_camMode = 0;
s16 D_8014049E_camCutCount = 0;

void Ski_InitCameras_80117480(void) {
    s16 i;
    s16 r;

    D_8014036C_camPitchP2 = 0x2000;
    D_80140368_camPitch = 0x2000;

    if (D_801403F8_raceFlags & SKI_RACE_MATCH_RACE) {
        for (i = 0; i < 2; i++) {
            D_80140448_camHeading[i] = D_80141E30_racers[D_80179D58_gridOrder[i]].heading;
        }
    } else {
        D_80140448_camHeading[0] = D_80141E30_racers[D_80140380_player1Char].heading;
    }

    if (D_801403F8_raceFlags & SKI_RACE_TITLE) {
        if (D_80140288_attractFirstRun != 0) {
            D_80140490_camRacer = 0;
            D_80140288_attractFirstRun = 0;
        } else {
            r = Ski_Rand_8011EF80() & 0xFF;
            D_80140490_camRacer = r % 5;
        }
    } else {
        D_80140490_camRacer = D_80140380_player1Char;
    }

    D_8014048E = -1;
    D_8014048C_camMode = -1;
    D_8014049E_camCutCount = 0;
}
