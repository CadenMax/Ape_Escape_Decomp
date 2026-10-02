#include "ctx.h"

extern s32 func_800240AC(s32, s32, s32);
extern s32 func_80024044(s32, s32);
extern s32 func_80026050(s32);

void Cutscene_StreamStart_8013644C(s32 pos, s32 mode) {
    do {
        while (func_800240AC(2, pos, 0) == 0) {
            ;
        }
        func_80024044(0, 0);
    } while (func_80026050(mode) == 0);
}
