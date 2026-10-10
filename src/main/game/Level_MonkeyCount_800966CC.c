#include "ctx.h"
typedef struct {u8 pad0,levelMonkeys,pad2,levelCoins;u8 pad4[12];} Entry; // Specter Coins in the level
s32 Level_MonkeyCount_800966CC(s32 index) {
 Entry *entries=(Entry *)0x80102400;
 if((u32)(index-24)<6)return 24;
 return entries[index].levelMonkeys;
}
// Coins in level `index`: per-level table byte 3; unlike Level_MonkeyCount it has no special case for 0x18-0x1D; no callers
s32 Level_CoinCount_800966FC(s32 index) {
 Entry *entries=(Entry *)0x80102400;
 return entries[index].levelCoins;
}
