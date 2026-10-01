#include "ctx.h"

typedef struct {
    s8 minute;                          // CdlLOC.minute (BCD)
    s8 second;                          // CdlLOC.second (BCD)
    s8 sector;                          // CdlLOC.sector (BCD)
} Unk8010E43C;

Unk8010E43C *CdIntToPos_8010E43C(s32 sector, Unk8010E43C *pos) {
    s32 total;
    s32 secs;
    s32 frames;
    s32 mins;
    s32 s;

    total = sector + 0x96;
    secs = total / 75;
    frames = total % 75;
    mins = secs / 60;
    s = secs % 60;
    pos->sector = (frames / 10) * 16 + frames % 10;
    pos->second = (s / 10) * 16 + s % 10;
    pos->minute = (mins / 10) * 16 + mins % 10;
    return pos;
}
