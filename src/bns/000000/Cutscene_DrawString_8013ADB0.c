#include "ctx.h"

extern s32 Text_NextGlyph_8008DE48(s32 arg0, u16 *arg1);
extern void func_8008DAB0(s32 a, s32 b, s32 c);

void Cutscene_DrawString_8013ADB0(s32 arg0, s32 arg1) {
    u16 sp10;

    while (1) {
        arg0 = Text_NextGlyph_8008DE48(arg0, &sp10);
        if (sp10 == 0) {
            break;
        }
        func_8008DAB0(sp10, arg1, 0);
    }
}
