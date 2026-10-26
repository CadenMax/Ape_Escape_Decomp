// These functions are declared below with the call types this file's shipped code needs, not from their headers.
#define DECLARES_Banana_PadSetConnected_8010180C
#include "ctx.h"
#include "banana.h"

// Declared as taking value as u8 (the definition takes s8): the shipped code in this file needs it.
void Banana_PadSetConnected_8010180C(BananaPad *pad, s32 port, u8 value);

extern void PadInitDirect_80113D84(u8 *buf0, u8 *buf1);
extern void PadStartCom_80111DB4(void);
extern void Banana_PadCheckPort_801015A4(BananaPad *, s32);
void Banana_PadInit_80101514(BananaPad *obj,u8 connected0,u8 connected1) {
 s32 i;
 Banana_PadSetConnected_8010180C(obj,0,connected0);
 Banana_PadSetConnected_8010180C(obj,1,connected1);
 PadInitDirect_80113D84((u8 *)&obj->rx[0],(u8 *)&obj->rx[1]);
 PadStartCom_80111DB4();

 for(i=0;i<2;i++)if(obj->connected[i])Banana_PadCheckPort_801015A4(obj,i);
}
