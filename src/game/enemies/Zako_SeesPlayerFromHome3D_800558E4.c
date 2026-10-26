#include "ctx.h"
#include "player.h"
#include "zako.h"

extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);
extern void VectorNormalSS(SVECTOR *, SVECTOR *);

// No callers: 3D twin of Zako_SeesPlayerFromHome_80056694 - player within searchRadius of home and normalised (player - pos) . dir > minDot (viewAngle = fovDeg degrees)
s32 Zako_SeesPlayerFromHome3D_800558E4(Zako *z, s32 fovDeg, s32 minDot) {
    SVECTOR d;
    s32 dot;

    if (Zako_IsPlayerOutOfRange_8005656C(z, z->homeX, z->posY, z->homeZ, z->searchRadius) != 0) {
        return 0;
    }

    z->viewAngle = (fovDeg << 12) / 360;
    d.vx = D_800EC2A0_player.posX - *(u16 *)&z->posX;
    d.vy = D_800EC2A0_player.posY - z->posY;
    d.vz = D_800EC2A0_player.posZ - *(u16 *)&z->posZ;
    VectorNormalSS(&d, &d);
    dot = (d.vx * z->dir.vx) + (d.vy * z->dir.vy) + (d.vz * z->dir.vz);
    return minDot < (dot / 4096);
}
