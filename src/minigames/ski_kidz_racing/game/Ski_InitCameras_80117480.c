#include "ctx.h"
#include "skiracer.h"

extern u16 D_801403F8_raceFlags;
extern s32 D_8014036C_camPitchP2;
extern s32 D_80140368_camPitch;
extern s32 D_80140448_camHeading[2];
extern s16 D_80179D58_gridOrder[];
extern SkiRacer D_80141E30_racers[];
extern s16 D_80140380_player1Char;
extern s32 D_80140288_attractFirstRun;
extern s16 D_80140490_camRacer;
extern s16 D_8014048E; // set -1 here; nothing reads it
extern s16 D_8014048C_camMode;
extern s16 D_8014049E_camCutCount;
extern s32 Ski_Rand_8011EF80(void);

void Ski_InitCameras_80117480(void) {
    s16 i;
    s16 r;

    D_8014036C_camPitchP2 = 0x2000;
    D_80140368_camPitch = 0x2000;

    if (D_801403F8_raceFlags & 0x400) {
        for (i = 0; i < 2; i++) {
            D_80140448_camHeading[i] = D_80141E30_racers[D_80179D58_gridOrder[i]].heading;
        }
    } else {
        D_80140448_camHeading[0] = D_80141E30_racers[D_80140380_player1Char].heading;
    }

    if (D_801403F8_raceFlags & 0x20) {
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
