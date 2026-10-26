#include "ctx.h"
#include "libgpu.h"
#include "banana.h"
#include "mini3_libgpu.h"

void Banana_DispSetEnvs_801011B0(BananaDisp *obj,s16 x,s16 y,s16 x2,s16 y2,s16 w,s16 h) {
 SetDefDrawEnv_80108400(&obj->drawEnv[0],x,y,w,h);
 SetDefDrawEnv_80108400(&obj->drawEnv[1],x2,y2,w,h);
 SetDefDispEnv_801084B4((struct S_801084B4 *)&obj->dispEnv[0],x,y,w,h);
 SetDefDispEnv_801084B4((struct S_801084B4 *)&obj->dispEnv[1],x2,y2,w,h);
}
