#include "ctx.h"
extern void func_801011B0(void *,s16,s16,s16,s16,s16,s16);
extern void func_80108ED0(void *);
extern void func_8010909C(void *);
extern void func_801012B0(void *,u8,u8,u8);
extern void func_80101294(void *,u8);
extern void func_801087D4(s32);
extern void func_80108C90(void *,s32);
void func_801010C0(u8 *obj,s16 x,s16 y,s16 x2,s16 y2,s16 w,s16 h,u8 flag,u8 r,u8 g,u8 b) {
 func_801011B0(obj,x,y,x2,y2,w,h);
 func_80108ED0(obj+0x8C);
 func_8010909C(obj+0x158);
 func_801012B0(obj,r,g,b);
 func_80101294(obj,flag);
 func_801087D4(1);
 func_80108C90(obj,16);
 func_80108C90(obj+0x40,16);
 *(void **)(obj+0x80)=obj;
 obj[0x84]=0;
}
