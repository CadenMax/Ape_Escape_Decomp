#include "ctx.h"
#include "game.h"
typedef struct { u16 a,xaTrack; s16 startDelay,d; u16 modelFile,f; } Entry; // file id (0x45-0x49) of the model file loaded to 0x80154000 (load list D_80136E34_loadList entry 1) and bound by GameOver_LoadModels_80136780
typedef struct { char pad[0x48]; s32 variantIndex,xaTrack,d,startDelay; } State; // frames before the character appears
extern Game D_800EC410_game;
extern State D_80137010_camera;
extern Entry D_80136E4C_variants[];
extern u16 D_80136E3C_loadListModelFile;
extern s32 Save_StageStatus_80096660(s32);
extern s32 Save_ProgressByte_8009648C(s32);
// Chooses one of 14 game-over variants (XA line, delay, animation, model file), adjusted by story progress.
void GameOver_PickVariant_80136C94(void) {
    s32 index = D_800EC410_game.frame % 14;
    switch (index) {
    case 0: case 1: case 2:
        if (Save_StageStatus_80096660(0x11) > 0 && Save_ProgressByte_8009648C(4) != 5) index += 6;
        break;
    case 3: case 4: case 5:
        if (Save_StageStatus_80096660(0x11) > 0 && Save_ProgressByte_8009648C(5) != 5) index += 3;
        break;
    case 9: case 10:
        if (Save_ProgressByte_8009648C(8) == 5) index -= 2;
        break;
    case 11: case 12: case 13:
        if (Save_ProgressByte_8009648C(0xC) == 5) index -= 5;
        break;
    case 6: case 7: case 8: break;
    }

    D_80137010_camera.variantIndex = index;
    D_80137010_camera.xaTrack = D_80136E4C_variants[index].xaTrack;
    D_80137010_camera.d = D_80136E4C_variants[index].d;
    D_80137010_camera.startDelay = D_80136E4C_variants[index].startDelay;
    D_80136E3C_loadListModelFile = D_80136E4C_variants[index].modelFile;
}
