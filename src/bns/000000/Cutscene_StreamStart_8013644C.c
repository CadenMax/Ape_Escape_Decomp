#include "ctx.h"

extern s32 func_800240AC(s32, s32, s32);
extern s32 func_80024044(s32, s32);
extern s32 func_80026050(s32);

void Cutscene_StreamStart_8013644C(s32 arg0, s32 arg1) {
    do {
        while (func_800240AC(2, arg0, 0) == 0) {
            ;
        }
        func_80024044(0, 0);
    } while (func_80026050(arg1) == 0);
}
