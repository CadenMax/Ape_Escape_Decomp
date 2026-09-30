#include "ctx.h"
#include "player.h"

typedef struct Struct800558E4 {
    char unk00[0x24];
    u16 unk24;
    char unk26[0x2];
    s32 unk28;
    u16 unk2C;
    char unk2E[0x60 - 0x2E];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    char unk66[0x9A - 0x66];
    s16 unk9A;
    char unk9C[0x2];
    s16 unk9E;
    char unkA0[0x2];
    s16 unkA2;
    s16 unkA4;
} Struct800558E4;

extern Player D_800EC2A0_player;
extern s32 Zako_IsPlayerOutOfRange_8005656C(Struct800558E4 *, s32, s32, s32, s32);
extern void func_80030200(SVECTOR *, SVECTOR *);

// // No callers: 3D twin of Zako_SeesPlayerFromHome_80056694 - player within searchRadius of home and normalised (player - pos) . dir > minDot (viewAngle = fovDeg degrees)
s32 Zako_SeesPlayerFromHome3D_800558E4(Struct800558E4 *z, s32 fovDeg, s32 minDot) {
    SVECTOR d;
    s32 dot;

    if (Zako_IsPlayerOutOfRange_8005656C(z, z->unk9A, z->unk28, z->unk9E, z->unkA4) != 0) {
        return 0;
    }
    z->unkA2 = (fovDeg << 12) / 360;
    d.vx = D_800EC2A0_player.posX - z->unk24;
    d.vy = D_800EC2A0_player.posY - (u16) z->unk28;
    d.vz = D_800EC2A0_player.posZ - z->unk2C;
    func_80030200(&d, &d);
    dot = (d.vx * z->unk60) + (d.vy * z->unk62) + (d.vz * z->unk64);
    return minDot < (dot / 4096);
}
