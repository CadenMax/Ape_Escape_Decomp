#include "ctx.h"
#include "player.h"

typedef struct Unk80048D30 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    u8 pad18[0x40 - 0x18];
    s32 unk40;
} Unk80048D30;

typedef struct Vec3s16 {
    s16 vx;
    s16 vy;
    s16 vz;
} Vec3s16;

extern Player D_800EC2A0_player;
extern s32 Math_AngleXZ_80046360(s32 arg0, s32 arg1);

void func_80048D30(Unk80048D30 *arg0, Vec3s16 *arg1, s32 arg2) {
    arg0->unk12 = arg1->vx;
    arg0->unk14 = arg1->vy + arg0->unk8;
    arg0->unk16 = arg1->vz;
    arg0->unkA = arg1->vx - ((D_800EC2A0_player.dir.vx * arg2) >> 12);
    arg0->unkC = arg1->vy + arg0->unk6;
    arg0->unkE = arg1->vz - ((D_800EC2A0_player.dir.vz * arg2) >> 12);
    arg0->unk40 = Math_AngleXZ_80046360(-D_800EC2A0_player.dir.vx, -D_800EC2A0_player.dir.vz);
}
