#include "ctx.h"

typedef struct {
    s32 x;
    s32 y;
} __attribute__((packed)) UnkStruct8;

extern void *D_800E6998_camCur;

void Camera_GetCurrentAt_8004B56C(UnkStruct8 *arg0) {
    UnkStruct8 *src = (UnkStruct8 *)((u8 *)D_800E6998_camCur + 0x12);
    *arg0 = *src;
}
