#include "ctx.h"

typedef struct {
    s32 x : 10;
    s32 y : 12;
    s32 z : 10;
} Packed;

typedef struct {
    u8 pad0[4];
    u16 unk4;
} AnimHeader;

typedef struct {
    u8 pad0[4];
    s16 unk4;
    s16 unk6;
    s16 unk8;
} AnimOut;

typedef struct {
    AnimHeader *unk0;
    u8 pad4[8];
    AnimOut *unkC;
    u8 pad10[8];
    Packed *unk18;
} AnimObj;

extern SVECTOR D_800F4BF0_boneAngles[];

void Anim_BlendFrames_80014FC0(AnimObj *arg0, s32 arg1, s32 arg2, s32 t) {
    Packed *p1;
    Packed *p2;
    s32 i;
    s32 a;
    s32 b;
    s32 count;

    count = arg0->unk0->unk4;
    p1 = arg0->unk18 + (count + 2) * arg1;
    p2 = arg0->unk18 + (count + 2) * arg2;

    for (i = 0; i < count; i++) {
        a = p1[i + 2].x * 4;
        b = p2[i + 2].x * 4;
        if (b - a > 0x800) {
            a += 0x1000;
        } else if (b - a < -0x800) {
            b += 0x1000;
        }
        D_800F4BF0_boneAngles[i].vx = (a * (0x1000 - t) + b * t) / 0x1000;

        a = p1[i + 2].y * 4;
        b = p2[i + 2].y * 4;
        if (b - a > 0x800) {
            a += 0x1000;
        } else if (b - a < -0x800) {
            b += 0x1000;
        }
        D_800F4BF0_boneAngles[i].vy = (a * (0x1000 - t) + b * t) / 0x1000;

        a = p1[i + 2].z * 4;
        b = p2[i + 2].z * 4;
        if (b - a > 0x800) {
            a += 0x1000;
        } else if (b - a < -0x800) {
            b += 0x1000;
        }
        D_800F4BF0_boneAngles[i].vz = (a * (0x1000 - t) + b * t) / 0x1000;
    }

    arg0->unkC->unk4 = (p1[1].x * (0x1000 - t) + p2[1].x * t) / 0x1000;
    arg0->unkC->unk8 = (p1[1].z * (0x1000 - t) + p2[1].z * t) / 0x1000;
    arg0->unkC->unk6 = (p1[1].y * (0x1000 - t) + p2[1].y * t) / 0x1000;
}
