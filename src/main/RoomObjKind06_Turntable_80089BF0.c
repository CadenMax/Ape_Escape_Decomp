#include "ctx.h"
#include "player.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s32 unk8;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    u16 unk12;
    s32 unk14;
    s32 unk18;
    s16 unk1C;
    s16 unk1E;
} Unk80089BF0;

extern Player D_800EC2A0_player;

extern s32 func_800145F0(s32 arg0, s32 arg1);
extern s32 Vec_Length_80046638(s32 arg0, s32 arg1, s32 arg2);
extern s32 func_8002FC40(s32 arg0);
extern s32 func_8002FB70(s32 arg0);

s32 RoomObjKind06_Turntable_80089BF0(Unk80089BF0 *obj, s16 id) {
    s32 ang;
    s32 ang2;
    s32 dist;
    s32 sc;
    s16 dx;
    s16 dy;
    s16 dz;

    ang = func_800145F0(D_800EC2A0_player.posZ - obj->unk4, D_800EC2A0_player.posX - obj->unk0);
    if (ang < 0) {
        ang += 0x1000;
    }
    if ((obj->unk12 & 0xF000) == 0) {
        sc = obj->unk1C;
        ang2 = ((((ang * sc) / 4096) + obj->unkC) << 12) / sc;
    } else {
        sc = obj->unk1C;
        ang2 = ((((ang * sc) / 4096) - obj->unkC) << 12) / sc;
    }
    dist = Vec_Length_80046638(D_800EC2A0_player.posX - obj->unk0, 0, D_800EC2A0_player.posZ - obj->unk4);
    dx = ((dist * func_8002FC40(ang)) / 4096) - ((dist * func_8002FC40(ang2)) / 4096);
    dz = ((dist * func_8002FB70(ang)) / 4096) - ((dist * func_8002FB70(ang2)) / 4096);
    dy = 0;
    if (dx == 0 && dz == 0) {
        obj->unkC = obj->unkC + 1;
    } else {
        obj->unkC = 1;
    }
    if (D_800EC2A0_player.floorObj == id) {
        D_800EC2A0_player.posX += dx;
        D_800EC2A0_player.posY += dy;
        D_800EC2A0_player.posZ += dz;
    }
    return 0;
}
