#include "ctx.h"
#include "player.h"

typedef struct Struct800558E4 {
    char unk00[0x24];
    u16 posX;
    char unk26[0x2];
    s32 posY;
    u16 posZ;
    char unk2E[0x60 - 0x2E];
    s16 dirX;                           // facing (Zako.dir split into s16s)
    s16 dirY;                           // facing (Zako.dir split into s16s)
    s16 dirZ;                           // facing (Zako.dir split into s16s)
    char unk66[0x9A - 0x66];
    s16 homeX;
    char unk9C[0x2];
    s16 homeZ;
    char unkA0[0x2];
    s16 viewAngle;
    s16 searchRadius;
} Struct800558E4;

extern Player D_800EC2A0_player;
extern s32 Zako_IsPlayerOutOfRange_8005656C(Struct800558E4 *, s32, s32, s32, s32);
extern void VectorNormalSS(SVECTOR *, SVECTOR *);

// No callers: 3D twin of Zako_SeesPlayerFromHome_80056694 - player within searchRadius of home and normalised (player - pos) . dir > minDot (viewAngle = fovDeg degrees)
s32 Zako_SeesPlayerFromHome3D_800558E4(Struct800558E4 *z, s32 fovDeg, s32 minDot) {
    SVECTOR d;
    s32 dot;

    if (Zako_IsPlayerOutOfRange_8005656C(z, z->homeX, z->posY, z->homeZ, z->searchRadius) != 0) {
        return 0;
    }

    z->viewAngle = (fovDeg << 12) / 360;
    d.vx = D_800EC2A0_player.posX - z->posX;
    d.vy = D_800EC2A0_player.posY - (u16) z->posY;
    d.vz = D_800EC2A0_player.posZ - z->posZ;
    VectorNormalSS(&d, &d);
    dot = (d.vx * z->dirX) + (d.vy * z->dirY) + (d.vz * z->dirZ);
    return minDot < (dot / 4096);
}
