#include "ctx.h"
#include "banana.h"

extern void Banana_DancerArmStart_80104410(BananaDancer *, s32, u8, u8, u8);
void Banana_DancerSetArms_80104390(BananaDancer *obj,u8 dst0,u8 mode0,u8 dur0,u8 dst1,u8 mode1,u8 dur1) {
 Banana_DancerArmStart_80104410(obj,0,dst0,mode0,dur0);
 Banana_DancerArmStart_80104410(obj,1,dst1,mode1,dur1);
}
