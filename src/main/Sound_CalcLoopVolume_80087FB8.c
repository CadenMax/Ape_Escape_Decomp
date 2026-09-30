#include "ctx.h"

typedef struct {
    u16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Unk80087FB8;

typedef struct {
    s16 unk0;
    s16 unk2;
} Unk80087FB8Out;

extern u32 D_800EC310_playerStateFlags;
extern SVECTOR D_800BF748_soundListener;
extern s32 func_800303E0(s32);

s32 Sound_CalcLoopVolume_80087FB8(Unk80087FB8 *arg0, Unk80087FB8Out *arg1) {
    s32 dist;
    s32 rad;
    s32 valx;
    s32 valz;
    s32 mode;
    s32 h;

    arg1->unk2 = 0;
    arg1->unk0 = 0;
    mode = (s16)(arg0->unk0 & 0xF000);
    h = arg0->unk6 - arg0->unkC;
    if ((D_800EC310_playerStateFlags & 0xF0) == 0xC0) {
        return 0;
    }
    if (mode == 0x3000) {
        dist = func_800303E0(((s32)D_800BF748_soundListener.vy - h) * ((s32)D_800BF748_soundListener.vy - h) +
                             ((s32)D_800BF748_soundListener.vz - arg0->unk8) * ((s32)D_800BF748_soundListener.vz - arg0->unk8));
        rad = arg0->unkE;
        if (rad < dist) {
            return 0;
        }
        if (dist >= 0x801) {
            valx = ((rad - dist) << 12) / (rad - 0x800);
        } else {
            valx = 0x1000;
        }
        valz = valx;
    } else {
        dist = func_800303E0(((s32)D_800BF748_soundListener.vy - h) * ((s32)D_800BF748_soundListener.vy - h) +
                             ((s32)D_800BF748_soundListener.vx - arg0->unk4) * ((s32)D_800BF748_soundListener.vx - arg0->unk4));
        rad = arg0->unkA;
        if (rad < dist) {
            return 0;
        }
        if (dist < 0x801) {
            valx = 0x1000;
        } else {
            valx = ((rad - dist) << 12) / (rad - 0x800);
        }
        valz = valx;
    }
    arg1->unk2 = valz;
    arg1->unk0 = valx;
    if (valz < 8 && valx < 8) {
        return 0;
    }
    return 1;
}
