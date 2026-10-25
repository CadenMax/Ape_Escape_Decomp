#include "ctx.h"

// The pad object: two PadInitDirect receive buffers, then a connected flag per port.
typedef struct {
    u8 unk00[8];
    u8 rxBuf[2][0x22];                  // 0x08 PadInitDirect receive buffers, port 0 and 1
    u8 connected[2];                    // 0x4C per port (Banana_PadSetConnected_8010180C)
} PadObj;

extern void Banana_PadSetConnected_8010180C(void *,s32,u8);
extern void PadInitDirect_80113D84(u8 *buf0, u8 *buf1);
extern void PadStartCom_80111DB4(void);
extern void Banana_PadCheckPort_801015A4(void *,s32);
void Banana_PadInit_80101514(PadObj *obj,u8 connected0,u8 connected1) {
 s32 i;
 Banana_PadSetConnected_8010180C(obj,0,connected0);
 Banana_PadSetConnected_8010180C(obj,1,connected1);
 PadInitDirect_80113D84(obj->rxBuf[0],obj->rxBuf[1]);
 PadStartCom_80111DB4();

 for(i=0;i<2;i++)if(obj->connected[i])Banana_PadCheckPort_801015A4(obj,i);
}
