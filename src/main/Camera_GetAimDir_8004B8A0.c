#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;

void Camera_GetAimDir_8004B8A0(s32 unused, s32 mode, SVECTOR *out) {
    switch (mode) {
    case 0:
        *out = D_800EC2A0_player.dir;
        break;
    case 1:
        out->vx = 0;
        out->vy = 0;
        out->vz = 0;
        break;
    case 2:
        out->vx = 0;
        out->vy = 0;
        out->vz = 0;
        break;
    }
}
