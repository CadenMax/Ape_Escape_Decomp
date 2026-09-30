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
extern s32 D_800B2214;
extern s32 D_800B2218;

extern void Sound_PlaySEAt_80087AF8(s32, Vec16_3 *);
extern s32 Sound_PlayLooped_800879B8(s16, s16);
extern void Sound_StopSE_80088144(s32, s16);
extern void Sound_SetSEPosVolume_80087C0C(s32, s16, s32, Vec16_3 *);
extern void Sound_SetSEPitch_80087D00(s32, s16, s16);

s32 RCCar_EngineSound_80072A74(Struct80072A74 *arg0) {
    Vec16_3 sp10;
    s32 dx;
    s32 dz;
    s32 sum;
    s16 val;

    dx = arg0->unkC;
    dz = arg0->unk14;
    if (dx < 0) {
        dx = -dx;
    }
    if (dz < 0) {
        dz = -dz;
    }
    if ((s16) (dx + dz) < 3) {
        if (D_800B21B0_rcCarEngineSe.unk2 != 0) {
            Sound_StopSE_80088144(0x16, D_800B21B0_rcCarEngineSe.unk0);
            sp10.x = arg0->unk0;
            sp10.y = arg0->unk4;
            sp10.z = arg0->unk8;
            Sound_PlaySEAt_80087AF8(0x17, &sp10);
            D_800B2214 = 0xD00;
            D_800B21B0_rcCarEngineSe.unk2 = 0;
            D_800B2218 = 0;
        }
        return 0;
    }
    if (D_800B21B0_rcCarEngineSe.unk2 == 0) {
        D_800B21B0_rcCarEngineSe.unk0 = Sound_PlayLooped_800879B8(1, 0x16);
        D_800B21B0_rcCarEngineSe.unk2 = 1;
    }
    sp10.x = arg0->unk0;
    sp10.y = arg0->unk4;
    sp10.z = arg0->unk8;
    Sound_SetSEPosVolume_80087C0C(0x16, D_800B21B0_rcCarEngineSe.unk0, 0x1000, &sp10);
    sum = arg0->unkC * arg0->unkC + arg0->unk14 * arg0->unk14;
    val = D_800B2214 + (sum - D_800B2218);
    if (val >= 0x2000) {
        val = 0x1FFF;
    }
    if (val < 0) {
        val = 0;
    }
    if (D_800B2214 != val) {
        Sound_SetSEPitch_80087D00(0x16, D_800B21B0_rcCarEngineSe.unk0, val);
    }
    D_800B2214 = val;
    D_800B2218 = (s16) sum;
    return 0;
}
