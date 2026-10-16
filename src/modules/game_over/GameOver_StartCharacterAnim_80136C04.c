#include "ctx.h"

typedef struct Unk80136E4C {
    u8 unk0;
    u8 anim;                            // animation the character starts with
    u8 unk2;
    u8 unk3;
    s32 unk4;
    s32 unk8;
} Unk80136E4C;

typedef struct Unk80136F88 {
    s32 unk00[10];
    s32 posY;                           // position y
    s32 unk2C[11];
    s16 unk58;
    s16 unk5A;
    s16 animFrame;                      // current animation frame
    s16 anim;                           // current animation
    s16 dirX;                           // facing direction x
    s16 unk62;
    s16 dirZ;                           // facing direction z
    s16 unk66;
    s16 unk68;
    s16 unk6A;
    s16 unk6C;
    s16 unk6E;
    s16 loopAnim;                       // -1 = hold the last frame
    s16 unk72;
    u16 *anims;                         // {start, end} per animation (read as u16 pairs)
} Unk80136F88;

extern s32 D_80137058_variantIndex;
extern Unk80136E4C D_80136E4C_variants[];
extern Unk80136F88 D_80136F88_character;

void GameOver_StartCharacterAnim_80136C04(void) {
    s32 i;
    s32 idx;
    u16 val;

    i = D_80137058_variantIndex;
    idx = D_80136E4C_variants[i].anim;
    val = D_80136F88_character.anims[idx * 2];
    D_80136F88_character.dirX = -0x400;
    D_80136F88_character.dirZ = -0x1000;
    D_80136F88_character.loopAnim = -1;
    D_80136F88_character.anim = idx;
    D_80136F88_character.posY = 0x200;
    D_80136F88_character.animFrame = val;
}
