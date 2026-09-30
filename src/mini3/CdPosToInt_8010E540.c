#include "ctx.h"

typedef struct BcdTime {
    u8 hours;
    u8 minutes;
    u8 seconds;
} BcdTime;

s32 CdPosToInt_8010E540(BcdTime *arg0) {
    u8 h;
    u8 m;
    u8 s;

    h = arg0->hours;
    m = arg0->minutes;
    s = arg0->seconds;
    return ((((((h >> 4) * 10) + (h & 0xF)) * 60) + (((m >> 4) * 10) + (m & 0xF))) * 75) + (((s >> 4) * 10) + (s & 0xF)) - 150;
}
