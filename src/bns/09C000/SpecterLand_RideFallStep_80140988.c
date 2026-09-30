#include "ctx.h"

typedef struct UnkD_800E7940 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} UnkD_800E7940;

extern UnkD_800E7940 D_800E7940_rideCar;

s32 SpecterLand_RideFallStep_80140988(void) {
    s32 temp_v1;

    temp_v1 = D_800E7940_rideCar.unk14 + 0x10;
    D_800E7940_rideCar.unk8 = D_800E7940_rideCar.unk8 + temp_v1;
    D_800E7940_rideCar.unk14 = temp_v1;
    D_800E7940_rideCar.unk0 = D_800E7940_rideCar.unk0 + (D_800E7940_rideCar.unkC / 2);
    D_800E7940_rideCar.unk4 = D_800E7940_rideCar.unk4 + (D_800E7940_rideCar.unk10 / 2);
    return 0;
}
