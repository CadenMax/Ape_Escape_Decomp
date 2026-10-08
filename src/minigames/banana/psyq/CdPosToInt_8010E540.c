#include "ctx.h"

// libcd CdlLOC: BCD minute, second, sector (the field names below are off by one unit)
typedef struct BcdTime {
    u8 hours;
    u8 minutes;
    u8 seconds;
} BcdTime;

s32 CdPosToInt_8010E540(BcdTime *pos) {
    u8 min;
    u8 sec;
    u8 sect;

    min = pos->hours;
    sec = pos->minutes;
    sect = pos->seconds;
    return ((((((min >> 4) * 10) + (min & 0xF)) * 60) + (((sec >> 4) * 10) + (sec & 0xF))) * 75) + (((sect >> 4) * 10) + (sect & 0xF)) - 150;
}
