#include "ctx.h"
#include "libgpu.h"
#include "banana.h"

extern void SetDefDrawEnv_80108400(void *,s16,s16,s16,s16);
extern void SetDefDispEnv_801084B4(void *,s16,s16,s16,s16);
void Banana_DispSetEnvs_801011B0(BananaDisp *obj,s16 x,s16 y,s16 x2,s16 y2,s16 w,s16 h) {
 SetDefDrawEnv_80108400(&obj->drawEnv[0],x,y,w,h);
 SetDefDrawEnv_80108400(&obj->drawEnv[1],x2,y2,w,h);
 SetDefDispEnv_801084B4(&obj->dispEnv[0],x,y,w,h);
 SetDefDispEnv_801084B4(&obj->dispEnv[1],x2,y2,w,h);
}
