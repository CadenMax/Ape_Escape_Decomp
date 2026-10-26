#include "ctx.h"
#include "libcd.h"
#include "mini3_libcd.h"

s32 CdPosToInt_8010E540(CdlLOC *pos) {
    u8 min;
    u8 sec;
    u8 sect;

    min = pos->minute;
    sec = pos->second;
    sect = pos->sector;
    return ((((((min >> 4) * 10) + (min & 0xF)) * 60) + (((sec >> 4) * 10) + (sec & 0xF))) * 75) + (((sect >> 4) * 10) + (sect & 0xF)) - 150;
}
