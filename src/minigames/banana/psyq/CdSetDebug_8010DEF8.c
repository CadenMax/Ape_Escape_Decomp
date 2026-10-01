#include "ctx.h"

extern s32 D_801176FC_cdDebugLevel;
extern char *D_80117718_cdComNames[];
extern char *D_80117798_cdIntrNames[];
extern char D_80100838_noneStr[];
extern s32 func_8010EB1C(void);

s32 CdSetDebug_8010DEF8(s32 level) {
    s32 old = D_801176FC_cdDebugLevel;
    D_801176FC_cdDebugLevel = level;
    return old;
}

char *func_8010DF0C(u8 com) {
    char *s;
    if (com < 0x1C) {
        s = D_80117718_cdComNames[com];
    } else {
        s = D_80100838_noneStr;
    }
    return s;
}

char *func_8010DF40(u8 arg0) {
    char *s;
    if (arg0 < 7) {
        s = D_80117798_cdIntrNames[arg0];
    } else {
        s = D_80100838_noneStr;
    }
    return s;
}

s32 func_8010DF74(void) {
    return func_8010EB1C();
}
