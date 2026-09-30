#include "ctx.h"
#include "player.h"
typedef struct { u16 x,y,z,pad,x2,y2,z2,pad2,x3,y3,z3; } Scratch;
extern Player D_800EC2A0_player;
extern void Camera_EaseAt_80047578(s32,s32,s32,s32);
extern void Camera_EaseEye_80047484(s32,s32,s32,s32);
void DextersIsland_CameraHook_8013D000(s32 actor) {
    Scratch* s = (Scratch*)0x1F800000;
    s32 height;
    s->x3 = D_800EC2A0_player.posX;
    s->y3 = D_800EC2A0_player.posY;
    s->z3 = D_800EC2A0_player.posZ;
    height = D_800EC2A0_player.moveY;
    s->x2 = s->x3 - 0x100;
    s->y2 = s->y3 - (height + 0x60);
    s->z2 = s->z3;
    s->x = s->x3 + 0x100;
    s->y = s->y3 - (height * 4 + 0x60);
    s->z = s->z3;
    Camera_EaseAt_80047578(actor,3,3,3);
    Camera_EaseEye_80047484(actor,3,3,3);
}
