#include "ctx.h"
#include "galaxymonkey.h"

extern GalaxyPlayer D_8013FC48_playersPl[2];

void GalaxyMonkey_UpdateVibration_8013E908(void) {
    s32 i;
    GalaxyPlayer *p;

    for (i = 0; i < 2; i++) {
        p = &D_8013FC48_playersPl[i];
        if (p->vibration != 0) {
            if (p->motorTime[0] > 0) {
                p->motorTime[0]--;
            } else {
                p->motor[0] = 0;
            }

            if (p->motorTime[1] > 0) {
                p->motorTime[1]--;
            } else {
                p->motor[1] = 0;
            }
        } else {
            p->motor[0] = 0;
            p->motor[1] = 0;
        }
    }
}
