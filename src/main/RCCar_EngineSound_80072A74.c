#include "ctx.h"

typedef struct {
    u16 x, y, z;
} Vec16_3;

typedef struct Struct80072A74 {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ u16 unk4;
    /* 0x06 */ u16 unk6;
    /* 0x08 */ u16 unk8;
    /* 0x0A */ u16 unkA;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
} Struct80072A74;

typedef struct StructB21B0 {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
} StructB21B0;

extern StructB21B0 D_800B21B0_rcCarEngineSe;
extern s32 D_800B2214_rcCarEnginePitch;
extern s32 D_800B2218_rcCarPrevSpeedSq;

extern void Sound_PlaySEAt_80087AF8(s32, Vec16_3 *);
extern s32 Sound_PlayLooped_800879B8(s16, s16);
extern void Sound_StopSE_80088144(s32, s16);
extern void Sound_SetSEPosVolume_80087C0C(s32, s16, s32, Vec16_3 *);
extern void Sound_SetSEPitch_80087D00(s32, s16, s16);

s32 RCCar_EngineSound_80072A74(Struct80072A74 *car) {
    Vec16_3 pos;
    s32 dx;
    s32 dz;
    s32 sum;
    s16 val;

    dx = car->unkC;
    dz = car->unk14;
    if (dx < 0) {
        dx = -dx;
    }
    if (dz < 0) {
        dz = -dz;
    }
    if ((s16) (dx + dz) < 3) {
        if (D_800B21B0_rcCarEngineSe.unk2 != 0) {
            Sound_StopSE_80088144(0x16, D_800B21B0_rcCarEngineSe.unk0);
            pos.x = car->unk0;
            pos.y = car->unk4;
            pos.z = car->unk8;
            Sound_PlaySEAt_80087AF8(0x17, &pos);
            D_800B2214_rcCarEnginePitch = 0xD00;
            D_800B21B0_rcCarEngineSe.unk2 = 0;
            D_800B2218_rcCarPrevSpeedSq = 0;
        }
        return 0;
    }
    if (D_800B21B0_rcCarEngineSe.unk2 == 0) {
        D_800B21B0_rcCarEngineSe.unk0 = Sound_PlayLooped_800879B8(1, 0x16);
        D_800B21B0_rcCarEngineSe.unk2 = 1;
    }
    pos.x = car->unk0;
    pos.y = car->unk4;
    pos.z = car->unk8;
    Sound_SetSEPosVolume_80087C0C(0x16, D_800B21B0_rcCarEngineSe.unk0, 0x1000, &pos);
    sum = car->unkC * car->unkC + car->unk14 * car->unk14;
    val = D_800B2214_rcCarEnginePitch + (sum - D_800B2218_rcCarPrevSpeedSq);
    if (val >= 0x2000) {
        val = 0x1FFF;
    }
    if (val < 0) {
        val = 0;
    }
    if (D_800B2214_rcCarEnginePitch != val) {
        Sound_SetSEPitch_80087D00(0x16, D_800B21B0_rcCarEngineSe.unk0, val);
    }
    D_800B2214_rcCarEnginePitch = val;
    D_800B2218_rcCarPrevSpeedSq = (s16) sum;
    return 0;
}
