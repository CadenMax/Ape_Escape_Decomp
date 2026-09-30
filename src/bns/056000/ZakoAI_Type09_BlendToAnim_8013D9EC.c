#include "ctx.h"
#include "zako.h"

typedef struct {
    u16 unk0;
    u16 unk2;
} Range;

void ZakoAI_Type09_BlendToAnim_8013D9EC(Zako *arg0, s32 arg1) {
    s32 len = ((Range *)arg0->animTable)[arg0->anim].unk2 - ((Range *)arg0->animTable)[arg0->anim].unk0;
    s32 cur = arg0->animFrame;
    s32 elapsed = cur - ((Range *)arg0->animTable)[arg0->anim].unk0;

    if (len / 2 < elapsed) {
        arg0->animFrame = cur + 2;
        if (arg0->animFrame >= ((Range *)arg0->animTable)[arg0->anim].unk2) {
            arg0->anim = arg1;
            arg0->animFrame = ((Range *)arg0->animTable)[arg0->anim].unk0;
        }
    } else if (((Range *)arg0->animTable)[arg0->anim].unk0 >= cur - 3) {
        arg0->anim = arg1;
        arg0->animFrame = ((Range *)arg0->animTable)[arg0->anim].unk0;
    } else {
        arg0->animFrame = cur - 3;
    }
}
