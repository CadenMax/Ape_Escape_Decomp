#include "ctx.h"

typedef void (*FuncPtr)(s32);
extern FuncPtr D_800AF220_camMotionHooks[];

void Camera_CallMotionHook_8004D8A0(s32 a0, s32 index) {
    D_800AF220_camMotionHooks[index](a0);
}
