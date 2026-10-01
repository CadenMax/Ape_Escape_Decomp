#include "ctx.h"
#include "zako.h"

typedef struct {
    u16 unk0;
    u16 unk2;
} Range;

void ZakoAI_Type09_BlendToAnim_8013D9EC(Zako *z, s32 nextAnim) {
    s32 len = ((Range *)z->animTable)[z->anim].unk2 - ((Range *)z->animTable)[z->anim].unk0;
    s32 cur = z->animFrame;
    s32 elapsed = cur - ((Range *)z->animTable)[z->anim].unk0;

    if (len / 2 < elapsed) {
        z->animFrame = cur + 2;
        if (z->animFrame >= ((Range *)z->animTable)[z->anim].unk2) {
            z->anim = nextAnim;
            z->animFrame = ((Range *)z->animTable)[z->anim].unk0;
        }
    } else if (((Range *)z->animTable)[z->anim].unk0 >= cur - 3) {
        z->anim = nextAnim;
        z->animFrame = ((Range *)z->animTable)[z->anim].unk0;
    } else {
        z->animFrame = cur - 3;
    }
}
