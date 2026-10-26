#include "ctx.h"
#include "libgpu.h"
#include "banana.h"
#include "mini3_libgpu.h"

extern void Banana_DispSetEnvs_801011B0(BananaDisp *obj, s16 x, s16 y, s16 x2, s16 y2, s16 w, s16 h);
extern void PutDispEnv(void *);
extern void SetDispMask_801087D4(s32);
void Banana_DispInit_801010C0(BananaDisp *obj,s16 x,s16 y,s16 x2,s16 y2,s16 w,s16 h,u8 flag,u8 r,u8 g,u8 b) {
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
