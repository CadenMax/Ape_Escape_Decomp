#include "ctx.h"
#include "roomobj.h"

// Race finish-line mechanism init (room 0x13 table entry 1, room 0x24 entry 0): zeroes state and unk16.
s32 Mechanism_RaceGoalInit_8013D000(Mechanism *spawn) {
    spawn->state = 0;
    spawn->unk16 = 0;
    return 0;
}
