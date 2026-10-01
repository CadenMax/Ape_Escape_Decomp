#include "ctx.h"
extern u32 D_800DFE90_raceFlags,D_800DFEB8_briefedEras;
extern s32 Room_Kind_80010CA4(s32);
// Buzz Attack race flags: `kind` 19 (race 1, room 0x13) -> low byte of
// D_800DFE90_raceFlags, otherwise (36, race 2) the high byte; bit 0x10 marks it done.
s32 Save_RaceFlags_80096590(s32 kind) {
 if(kind==19)return (u8)D_800DFE90_raceFlags;
 return (D_800DFE90_raceFlags&0xFF00)>>8;
}
s32 func_800965BC(s32 index) {
 D_800DFEB8_briefedEras |= 1<<Room_Kind_80010CA4(index);
 return 0;
}
