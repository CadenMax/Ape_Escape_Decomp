#include "ctx.h"
#include "zako.h"

typedef struct {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
} Range;

void ZakoAI_Type09_FinishOrRewindToAnim_8013D9EC(Zako *z, s32 nextAnim) {
    s32 len = ((Range *)z->animTable)[z->anim].end - ((Range *)z->animTable)[z->anim].start;
    s32 cur = z->animFrame;
    s32 elapsed = cur - ((Range *)z->animTable)[z->anim].start;

    if (len / 2 < elapsed) {
        z->animFrame = cur + 2;
        if (z->animFrame >= ((Range *)z->animTable)[z->anim].end) {
            z->anim = nextAnim;
            z->animFrame = ((Range *)z->animTable)[z->anim].start;
        }
    } else if (((Range *)z->animTable)[z->anim].start >= cur - 3) {
        z->anim = nextAnim;
        z->animFrame = ((Range *)z->animTable)[z->anim].start;
    } else {
        z->animFrame = cur - 3;
    }
}
