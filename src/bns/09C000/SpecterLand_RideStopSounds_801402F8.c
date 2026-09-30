#include "ctx.h"

typedef struct Unk801434C0 {
    s16 unk0;
    s16 unk2;
} Unk801434C0;

typedef struct Unk800E7940 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
} Unk800E7940;

extern Unk801434C0 D_801434C0_rollSEA;
extern Unk801434C0 D_801434C4_rollSEB;
extern Unk800E7940 D_800E7940_rideCar;

extern s32 Sound_StopLoop_800881A8(s32, s32);

s32 SpecterLand_RideStopSounds_801402F8(void) {
    Sound_StopLoop_800881A8(0x50AD, D_801434C0_rollSEA.unk0);
    D_801434C0_rollSEA.unk2 = 0;
    Sound_StopLoop_800881A8(0x50AE, D_801434C4_rollSEB.unk0);
    D_801434C4_rollSEB.unk2 = 0;
    D_800E7940_rideCar.unk0 = 0;
    D_800E7940_rideCar.unk8 = 0;
    D_800E7940_rideCar.unk4 = 0;
    D_800E7940_rideCar.unkC = 0;
    D_800E7940_rideCar.unk14 = 0;
    D_800E7940_rideCar.unk10 = 0;
    D_800E7940_rideCar.unk18 = 0;
    return 0;
}
