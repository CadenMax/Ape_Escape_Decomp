#include "ctx.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} Struct80072C48;

typedef struct {
    s16 unk0;
    s16 unk2;
} StructSfxHandle;

typedef struct {
    u8 pad0[0x8158];
    u16 unk8158;
} StructEC410;

extern StructEC410 D_800EC410;
extern StructSfxHandle D_800B21B4;
extern s16 D_800B221C;
extern s16 D_800B221E;
extern u32 D_800E5480;

extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern s32 func_800879B8(s16, s16);
extern void Sound_StopSE_80088144(s32, s16);

s32 func_80072C48(Struct80072C48 *arg0) {
    if (D_800EC410.unk8158 == 1) {
        if (D_800B221E == 0) {
            D_800B221C = 0x6E;
            D_800B221E = 2;
        } else {
            D_800B221C = 0;
            D_800B221E = D_800B221E - 1;
        }
        if (arg0->unkC != 0 || arg0->unk14 != 0 || (D_800E5480 & 0xFF00FF00) != 0) {
            goto play;
        }
    }
    if (D_800B21B4.unk2 != 0) {
        Sound_StopSE_80088144(0xAD, D_800B21B4.unk0);
        D_800B21B4.unk2 = 0;
    }
    D_800B221E = 0;
    D_800B221C = 0;
    return 0;
play:
    if (D_800B21B4.unk2 == 0) {
        D_800B21B4.unk0 = func_800879B8(0, 0xAD);
        D_800B21B4.unk2 = 1;
    }
    if (D_800B221C > 0) {
        Pad_Vibrate_8001418C(1, D_800B221C, D_800B221E);
    }
    return 0;
}
