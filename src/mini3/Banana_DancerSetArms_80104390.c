#include "ctx.h"
extern void Banana_DancerArmStart_80104410(void *,s32,u8,u8,u8);
void Banana_DancerSetArms_80104390(void *obj,u8 r0,u8 g0,u8 b0,u8 r1,u8 g1,u8 b1) {
 Banana_DancerArmStart_80104410(obj,0,r0,g0,b0);
 Banana_DancerArmStart_80104410(obj,1,r1,g1,b1);
}
