#include "ctx.h"
extern u32 D_800DFE90_raceFlags,D_800DFEB8_briefedEras;
extern s32 Room_Kind_80010CA4(s32);
// Race flags of `room` (callers pass 0x13 or 0x24): 0x13 -> low byte of
// D_800DFE90_raceFlags, otherwise the high byte. Save_SetRaceResult_800964BC sets 1 on any result and
// 0x10 on result 8; 8 marks the first result-8 run (the one that adds 5 coins) and is cleared by the next run.
s32 Save_RaceFlags_80096590(s32 room) {
 if(room==19)return (u8)D_800DFE90_raceFlags;
 return (D_800DFE90_raceFlags&0xFF00)>>8;
}
s32 func_800965BC(s32 index) {
 D_800DFEB8_briefedEras |= 1<<Room_Kind_80010CA4(index);
 return 0;
}
