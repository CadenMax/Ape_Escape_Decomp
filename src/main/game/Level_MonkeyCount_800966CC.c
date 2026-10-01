#include "ctx.h"
typedef struct {u8 pad0,value,pad2,value3;u8 pad4[12];} Entry;
s32 Level_MonkeyCount_800966CC(s32 index) {
 Entry *entries=(Entry *)0x80102400;
 if((u32)(index-24)<6)return 24;
 return entries[index].value;
}
s32 func_800966FC(s32 index) {
 Entry *entries=(Entry *)0x80102400;
 return entries[index].value3;
}
