#include "ctx.h"

extern s32 D_801176FC_cdDebugLevel;
extern char *D_80117718_cdComNames[];
extern char *D_80117798_cdIntrNames[];
extern char D_80100838_noneStr[];
extern s32 CD_sync(void);

s32 CdSetDebug_8010DEF8(s32 level) {
    s32 old = D_801176FC_cdDebugLevel;
    D_801176FC_cdDebugLevel = level;
    return old;
}

// libcd CdComstr
char *CdComstr_8010DF0C(u8 com) {
    char *s;

    if (com < 0x1C) {
        s = D_80117718_cdComNames[com];
    } else {
        s = D_80100838_noneStr;
    }

    return s;
}

// libcd CdIntstr
char *CdIntstr_8010DF40(u8 intr) {
    char *s;

    if (intr < 7) {
        s = D_80117798_cdIntrNames[intr];
    } else {
        s = D_80100838_noneStr;
    }

    return s;
}

// libcd CdSync(mode, result); both pass through a0/a1 to CD_sync
s32 CdSync_8010DF74(void) {
    return CD_sync();
}
