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

// // No callers: 3D twin of Zako_SeesPlayerFromHome_80056694 - player within searchRadius of home and normalised (player - pos) . dir > arg2 (viewAngle = arg1 degrees)
s32 Zako_SeesPlayerFromHome3D_800558E4(Struct800558E4 *arg0, s32 arg1, s32 arg2) {
    SVECTOR sp18;
    s32 temp;

    if (Zako_IsPlayerOutOfRange_8005656C(arg0, arg0->unk9A, arg0->unk28, arg0->unk9E, arg0->unkA4) != 0) {
        return 0;
    }
    arg0->unkA2 = (arg1 << 12) / 360;
    sp18.vx = D_800EC2A0_player.posX - arg0->unk24;
    sp18.vy = D_800EC2A0_player.posY - (u16) arg0->unk28;
    sp18.vz = D_800EC2A0_player.posZ - arg0->unk2C;
    func_80030200(&sp18, &sp18);
    temp = (sp18.vx * arg0->unk60) + (sp18.vy * arg0->unk62) + (sp18.vz * arg0->unk64);
    return arg2 < (temp / 4096);
}
