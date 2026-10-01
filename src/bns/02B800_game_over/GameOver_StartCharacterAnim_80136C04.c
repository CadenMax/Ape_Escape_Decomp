#include "ctx.h"

typedef struct Unk80136E4C {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s32 unk4;
    s32 unk8;
} Unk80136E4C;

typedef struct Unk80136F88 {
    s32 unk00[10];
    s32 unk28;
    s32 unk2C[11];
    s16 unk58;
    s16 unk5A;
    s16 unk5C;
    s16 unk5E;
    s16 unk60;
    s16 unk62;
    s16 unk64;
    s16 unk66;
    s16 unk68;
    s16 unk6A;
    s16 unk6C;
    s16 unk6E;
    s16 unk70;
    s16 unk72;
    u16 *unk74;
} Unk80136F88;

extern s32 D_80137058_variantIndex;
extern Unk80136E4C D_80136E4C_variants[];
extern Unk80136F88 D_80136F88_character;

void GameOver_StartCharacterAnim_80136C04(void) {
    s32 i;
    s32 idx;
    u16 val;

    i = D_80137058_variantIndex;
    idx = D_80136E4C_variants[i].unk1;
    val = D_80136F88_character.unk74[idx * 2];
    D_80136F88_character.unk60 = -0x400;
    D_80136F88_character.unk64 = -0x1000;
    D_80136F88_character.unk70 = -1;
    D_80136F88_character.unk5E = idx;
    D_80136F88_character.unk28 = 0x200;
    D_80136F88_character.unk5C = val;
}
