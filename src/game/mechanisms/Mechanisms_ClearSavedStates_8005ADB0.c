#include "ctx.h"
#include "game.h"

typedef struct Struct800B90F0 {
    s16 used;                           // -1 = free slot
    s16 room;                           // room the entry was saved in
    s16 index;                          // spawn entry index
    u8  entry[0x18];                    // the saved Mechanism copy (0x18 bytes)
} Struct800B90F0;

extern Struct800B90F0 D_800B90F0_mechanismSaves[0x40];
extern Game D_800EC410_game;
extern s16 D_800AFB00_slideZFlag;
extern s16 D_800AFB02_barrierFlag;
extern s16 D_800AFB04_poweredRideFlag;

s32 Mechanisms_ClearSavedStates_8005ADB0(void) {
    s32 i;

    for (i = 0; i < 0x40; i++) {
        D_800B90F0_mechanismSaves[i].used = -1;
        D_800B90F0_mechanismSaves[i].room = -1;
        D_800B90F0_mechanismSaves[i].index = -1;
    }

    if (D_800EC410_game.transitionReq.b != 2) {
        D_800AFB00_slideZFlag = 0;
        D_800AFB02_barrierFlag = 0;
        D_800AFB04_poweredRideFlag = 0;
    }

    return 0;
}
