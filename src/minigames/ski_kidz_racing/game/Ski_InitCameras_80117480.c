#include "ctx.h"
#include "skiracer.h"

extern u16 D_800BCEC0_raceFlags;
extern s32 D_800BCE34_camPitchP2;
extern s32 D_800BCE30_camPitch;
extern s32 D_800BCF10_camHeading[2];
extern s16 D_80179D58_gridOrder[];
extern SkiRacer D_80141E30_racers[];
extern s16 D_800BCE48_player1Char;
extern s32 D_800BCD50_attractFirstRun;
extern s16 D_800BCF58_camRacer;
extern s16 D_800BCF56;
extern s16 D_800BCF54_camMode;
extern s16 D_800BCF66_camShotTimer;
extern s32 Ski_Rand_8011EF80(void);

void Ski_InitCameras_80117480(void) {
    s16 i;
    s16 r;

    D_800BCE34_camPitchP2 = 0x2000;
    D_800BCE30_camPitch = 0x2000;
    if (D_800BCEC0_raceFlags & 0x400) {
        for (i = 0; i < 2; i++) {
            D_800BCF10_camHeading[i] = D_80141E30_racers[D_80179D58_gridOrder[i]].heading;
        }
    } else {
        D_800BCF10_camHeading[0] = D_80141E30_racers[D_800BCE48_player1Char].heading;
    }
    if (D_800BCEC0_raceFlags & 0x20) {
        if (D_800BCD50_attractFirstRun != 0) {
            D_800BCF58_camRacer = 0;
            D_800BCD50_attractFirstRun = 0;
        } else {
            r = Ski_Rand_8011EF80() & 0xFF;
            D_800BCF58_camRacer = r % 5;
        }
    } else {
        D_800BCF58_camRacer = D_800BCE48_player1Char;
    }
    D_800BCF56 = -1;
    D_800BCF54_camMode = -1;
    D_800BCF66_camShotTimer = 0;
}
