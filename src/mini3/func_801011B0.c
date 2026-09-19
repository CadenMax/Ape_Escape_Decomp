#include "ctx.h"
extern void func_80108400(void *,s16,s16,s16,s16);
extern void func_801084B4(void *,s16,s16,s16,s16);
void func_801011B0(u8 *obj,s16 x,s16 y,s16 x2,s16 y2,s16 w,s16 h) {
 func_80108400(obj+0x8C,x,y,w,h);
 func_80108400(obj+0xE8,x2,y2,w,h);
 func_801084B4(obj+0x144,x,y,w,h);
 func_801084B4(obj+0x158,x2,y2,w,h);
}
