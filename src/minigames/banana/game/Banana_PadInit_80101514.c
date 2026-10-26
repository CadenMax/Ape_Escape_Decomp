#include "ctx.h"
#include "banana.h"

extern void PadInitDirect_80113D84(u8 *buf0, u8 *buf1);
extern void PadStartCom_80111DB4(void);
extern void Banana_PadCheckPort_801015A4(BananaPad *, s32);
void Banana_PadInit_80101514(BananaPad *obj,u8 connected0,u8 connected1) {
 s32 i;
 // Called through a cast where the bytes need it: it passes u8 where the function takes s8.
 ((void (*)(BananaPad *, s32, u8))Banana_PadSetConnected_8010180C)(obj,0,connected0);
 // Called through a cast where the bytes need it: it passes u8 where the function takes s8.
 ((void (*)(BananaPad *, s32, u8))Banana_PadSetConnected_8010180C)(obj,1,connected1);
 PadInitDirect_80113D84((u8 *)&obj->rx[0],(u8 *)&obj->rx[1]);
 PadStartCom_80111DB4();

 for(i=0;i<2;i++)if(obj->connected[i])Banana_PadCheckPort_801015A4(obj,i);
}
