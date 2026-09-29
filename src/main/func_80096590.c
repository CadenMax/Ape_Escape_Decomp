#include "ctx.h"
extern u32 D_800DFE90,D_800DFEB8;
extern s32 Room_Kind_80010CA4(s32);
s32 func_80096590(s32 kind) {
 if(kind==19)return (u8)D_800DFE90;
 return (D_800DFE90&0xFF00)>>8;
}
s32 func_800965BC(s32 index) {
 D_800DFEB8 |= 1<<Room_Kind_80010CA4(index);
 return 0;
}
