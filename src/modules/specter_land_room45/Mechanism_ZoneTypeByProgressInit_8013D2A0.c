#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Zone {
    s32 type;                           // trigger zone type
    u8 pad4[0x24];
} Zone;

extern Game D_800EC410_game;

extern s32 Save_ProgressByte_8009648C(s32);

s32 Mechanism_ZoneTypeByProgressInit_8013D2A0(Mechanism *self) {
    if (D_800EC410_game.gameMode == 0x13) {
        return 0;
    }

    if (Save_ProgressByte_8009648C(10) != 5) {
        ((Zone *)D_800EC410_game.triggerZones)[4].type = 4;
    }

    return 0;
}
