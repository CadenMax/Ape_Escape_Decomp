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

extern void Banana_DispSetEnvs_801011B0(Disp *obj, s16 x, s16 y, s16 x2, s16 y2, s16 w, s16 h);
extern void PutDrawEnv_80108ED0(void *);
extern void PutDispEnv(void *);
extern void Banana_DispSetBgColor_801012B0(void *,u8,u8,u8);
extern void Banana_DispSetClearBg_80101294(void *,u8);
extern void SetDispMask_801087D4(s32);
extern void ClearOTag_80108C90(void *,s32);
void Banana_DispInit_801010C0(Disp *obj,s16 x,s16 y,s16 x2,s16 y2,s16 w,s16 h,u8 flag,u8 r,u8 g,u8 b) {
 Banana_DispSetEnvs_801011B0(obj,x,y,x2,y2,w,h);
 PutDrawEnv_80108ED0(&obj->drawEnv[0]);
 PutDispEnv(&obj->dispEnv[1]);
 Banana_DispSetBgColor_801012B0(obj,r,g,b);
 Banana_DispSetClearBg_80101294(obj,flag);
 SetDispMask_801087D4(1);
 ClearOTag_80108C90(obj->ot[0],16);
 ClearOTag_80108C90(obj->ot[1],16);
 obj->curOt=obj->ot[0];
 obj->bufIndex=0;
}
