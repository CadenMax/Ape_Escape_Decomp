#include "ctx.h"

extern s32 Room_Kind_80010CA4(s32);
extern u32 D_800DFEB8_briefedEras;

s32 Save_EraBriefed_800965F4(s32 arg0) {
    return (D_800DFEB8_briefedEras >> Room_Kind_80010CA4(arg0)) & 1;
}
