#include "ctx.h"

typedef struct UnkE7860 {
    s32 unk0;
    s32 unk4;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} UnkE7860;

extern UnkE7860 D_800E7860_zakoGen;
extern s32 D_800EC2C8_playerPosY;
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern int abs(int);

s32 ZakoAI_Type0B_IsSpikeOffRidePoint_8013D224(void) {
    s32 var_v0;

    if ((abs(D_800E7860_zakoGen.unkA - D_800EC2C8_playerPosY) >= 0x33) ||
        (var_v0 = 0, Player_WithinXZ_80057114(D_800E7860_zakoGen.unk8, D_800E7860_zakoGen.unkC, 0xFA) == 0)) {
        var_v0 = 1;
    }
    return var_v0;
}
