#include "ctx.h"

typedef struct {
    u16 x, y, z;
} Vec16_3;

typedef struct Struct80072A74 {
    u16 x;                              // CollisionShape.x (low half)
    u16 unk2; // 0x02
    u16 y;                              // CollisionShape.y (low half)
    u16 unk6; // 0x06
    u16 z;                              // CollisionShape.z (low half)
    u16 unkA; // 0x0A
    s32 moveX;                          // CollisionShape.moveX
    s32 unk10; // 0x10
    s32 moveZ;                          // CollisionShape.moveZ
} Struct80072A74;

typedef struct StructB21B0 {
    s16 loopSE;                         // Sound_PlayLooped handle of the engine loop (SE 0x16)
    s16 playing;                        // 1 while the engine loop plays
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

    dx = car->moveX;
    dz = car->moveZ;

    if (dx < 0) {
        dx = -dx;
    }

    if (dz < 0) {
        dz = -dz;
    }

    if ((s16) (dx + dz) < 3) {
        if (D_800B21B0_rcCarEngineSe.playing != 0) {
            Sound_StopSE_80088144(0x16, D_800B21B0_rcCarEngineSe.loopSE);
            pos.x = car->x;
            pos.y = car->y;
            pos.z = car->z;
            Sound_PlaySEAt_80087AF8(0x17, &pos);
            D_800B2214_rcCarEnginePitch = 0xD00;
            D_800B21B0_rcCarEngineSe.playing = 0;
            D_800B2218_rcCarPrevSpeedSq = 0;
        }

        return 0;
    }

    if (D_800B21B0_rcCarEngineSe.playing == 0) {
        D_800B21B0_rcCarEngineSe.loopSE = Sound_PlayLooped_800879B8(1, 0x16);
        D_800B21B0_rcCarEngineSe.playing = 1;
    }

    pos.x = car->x;
    pos.y = car->y;
    pos.z = car->z;
    Sound_SetSEPosVolume_80087C0C(0x16, D_800B21B0_rcCarEngineSe.loopSE, 0x1000, &pos);
    sum = car->moveX * car->moveX + car->moveZ * car->moveZ;
    val = D_800B2214_rcCarEnginePitch + (sum - D_800B2218_rcCarPrevSpeedSq);
    if (val >= 0x2000) {
        val = 0x1FFF;
    }

    if (val < 0) {
        val = 0;
    }

    if (D_800B2214_rcCarEnginePitch != val) {
        Sound_SetSEPitch_80087D00(0x16, D_800B21B0_rcCarEngineSe.loopSE, val);
    }

    D_800B2214_rcCarEnginePitch = val;
    D_800B2218_rcCarPrevSpeedSq = (s16) sum;
    return 0;
}
