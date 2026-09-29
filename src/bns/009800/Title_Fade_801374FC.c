#include "ctx.h"

extern short D_80137838_fadeState;
extern short D_8013783A_fadeLevel;
extern void Title_DrawFade_801375DC(void);

/* Fade state machine, D_80137838_fadeState: 0 fading in (level 30 -> 0), 1 idle,
 * 2 fading out to black, 3 fading out to white; returns -1 once a fade-out
 * reaches 31. */
s32 Title_Fade_801374FC(void) {
    switch (D_80137838_fadeState) {
    case 0:
        Title_DrawFade_801375DC();
        D_8013783A_fadeLevel--;
        if (D_8013783A_fadeLevel < 0) {
            D_80137838_fadeState = 1;
            D_8013783A_fadeLevel = 0;
        }
        break;
    case 1:
        break;
    case 2:
    case 3:
        Title_DrawFade_801375DC();
        D_8013783A_fadeLevel++;
        if (D_8013783A_fadeLevel >= 0x1F) {
            D_80137838_fadeState = 1;
            D_8013783A_fadeLevel = 0;
            return -1;
        }
        break;
    }
    return 0;
}
