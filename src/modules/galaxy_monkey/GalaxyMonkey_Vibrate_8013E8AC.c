#include "ctx.h"
#include "galaxymonkey.h"

extern GalaxyPlayer D_8013FC48_playersPl[];

void GalaxyMonkey_Vibrate_8013E8AC(s32 player, s32 motor, u8 power, s16 time) {
    GalaxyPlayer *entry = &D_8013FC48_playersPl[player];

    if (entry->vibration != 0) {
        switch (motor) {
        case 0:
            entry->motor[0] = power;
            entry->motorTime[0] = time;
            break;
        case 1:
            entry->motor[1] = power;
            entry->motorTime[1] = time;
            break;
        }
    }
}
