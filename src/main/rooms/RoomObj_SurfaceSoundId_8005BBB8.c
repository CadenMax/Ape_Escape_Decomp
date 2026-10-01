#include "ctx.h"

s32 RoomObj_SurfaceSoundId_8005BBB8(s32 surface) {
    switch ((s16)((surface & 0x1F) - 2)) {
    case 8:  return 0x75;
    case 13: return 0x7E;
    case 7:  return 0x2A;
    case 4:
    case 5:  return 0x80;
    case 0:
    case 1:  return 0x82;
    case 2:
    case 3:  return 0x81;
    case 15: return 0xB1;
    default: return -1;
    }
}
