#include "ctx.h"
extern void func_8010180C(void *,s32,u8);
extern void func_80113D84(void *,void *);
extern void func_80111DB4(void);
extern void func_801015A4(void *,s32);
void func_80101514(u8 *obj,u8 a,u8 b) {
 s32 i;
 func_8010180C(obj,0,a);
 func_8010180C(obj,1,b);
 func_80113D84(obj+8,obj+0x2A);
 func_80111DB4();
 for(i=0;i<2;i++)if(*(obj+i+0x4C))func_801015A4(obj,i);
}
