#include "ctx.h"
#include "player.h"
#include "camera.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} Vec4s;

extern Player D_800EC2A0_player;
extern Vec4s D_800E6980_camZoneBox;
extern void Camera_GetAimDir_8004B8A0(CameraActor *, s32, SVECTOR *);

void Camera_GetAimPoint_8004B914(CameraActor *arg0, s32 arg1, Vec4s *arg2) {
    SVECTOR sp10;

    switch (arg1) {
    case 0:
        arg2->x = D_800EC2A0_player.posX;
        arg2->y = D_800EC2A0_player.posY - 0x80;
        arg2->z = D_800EC2A0_player.posZ;
        Camera_GetAimDir_8004B8A0(arg0, 0, &sp10);
        arg2->x += (sp10.vx * arg0->aimFwd) >> 12;
        arg2->z += (sp10.vz * arg0->aimFwd) >> 12;
        arg2->y += arg0->aimUp;
        break;
    case 1:
        break;
    case 2:
        *arg2 = D_800E6980_camZoneBox;
        break;
    }
}
