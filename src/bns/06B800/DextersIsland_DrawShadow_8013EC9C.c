#include "ctx.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3i;

extern s16 Ground_GetHeight_80043420(s32 x, s32 y, s32 z);
extern void Shadow_Draw_8001F624(Vec3i *arg0, s32 arg1, s32 arg2, s32 arg3);

void DextersIsland_DrawShadow_8013EC9C(Vec3i *arg0, s32 arg1) {
    s16 ang;
    ang = Ground_GetHeight_80043420(arg0->x, arg0->y, arg0->z);
    Shadow_Draw_8001F624(arg0, ang, arg1, *(s32 *)0x1F8003FC);
}
