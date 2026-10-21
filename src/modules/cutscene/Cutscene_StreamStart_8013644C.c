#include "ctx.h"

extern s32 CdControl(s32, s32, s32);
extern s32 CdSync(s32, s32);
extern s32 CdRead2(s32);

void Cutscene_StreamStart_8013644C(s32 pos, s32 mode) {
    do {
        while (CdControl(2, pos, 0) == 0) {
            ;
        }

        CdSync(0, 0);
    } while (CdRead2(mode) == 0);
}
