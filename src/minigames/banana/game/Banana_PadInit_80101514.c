#include "ctx.h"
extern void Banana_PadSetConnected_8010180C(void *,s32,u8);
extern void PadInitDirect_80113D84(void *,void *);
extern void PadStartCom_80111DB4(void);
extern void Banana_PadCheckPort_801015A4(void *,s32);
void Banana_PadInit_80101514(u8 *obj,u8 a,u8 b) {
 s32 i;
 Banana_PadSetConnected_8010180C(obj,0,a);
 Banana_PadSetConnected_8010180C(obj,1,b);
 PadInitDirect_80113D84(obj+8,obj+0x2A);
 PadStartCom_80111DB4();
 for(i=0;i<2;i++)if(*(obj+i+0x4C))Banana_PadCheckPort_801015A4(obj,i);
}
