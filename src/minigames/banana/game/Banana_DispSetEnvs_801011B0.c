#include "ctx.h"
#include "libgpu.h"

// The display object: two ordering tables and a draw/display environment per buffer.
typedef struct {
    u32 ot[2][16];                      // 0x00 two 16-entry ordering tables
    u32 *curOt;                         // 0x80 ordering table being filled this frame (ot[bufIndex])
    u8 bufIndex;                        // 0x84 double-buffer index 0/1
    u8 pad85[7];
    DRAWENV drawEnv[2];                 // 0x8C
    DISPENV dispEnv[2];                 // 0x144
} Disp;

extern void SetDefDrawEnv_80108400(void *,s16,s16,s16,s16);
extern void SetDefDispEnv_801084B4(void *,s16,s16,s16,s16);
void Banana_DispSetEnvs_801011B0(Disp *obj,s16 x,s16 y,s16 x2,s16 y2,s16 w,s16 h) {
 SetDefDrawEnv_80108400(&obj->drawEnv[0],x,y,w,h);
 SetDefDrawEnv_80108400(&obj->drawEnv[1],x2,y2,w,h);
 SetDefDispEnv_801084B4(&obj->dispEnv[0],x,y,w,h);
 SetDefDispEnv_801084B4(&obj->dispEnv[1],x2,y2,w,h);
}
