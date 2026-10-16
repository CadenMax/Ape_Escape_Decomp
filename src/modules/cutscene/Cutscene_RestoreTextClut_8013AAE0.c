#include "ctx.h"
#include "cutscene.h"

extern CutRect D_8013C770_textClutRect;
extern u16 D_8013C788_savedTextClut[];

extern void LoadImage(CutRect *arg0, u16 *arg1);
extern void DrawSync(s32 arg0);

void Cutscene_RestoreTextClut_8013AAE0(void) {
    CutRect rect;

    rect = D_8013C770_textClutRect;
    LoadImage(&rect, D_8013C788_savedTextClut);
    DrawSync(0);
}
