#include "ctx.h"

extern int Save_ProgressByte_8009648C(int);
extern int Mechanism_GetState_8005BB7C(int);

s32 TrickCastle_BossIntroDone_8013D0C8(void) {
    s32 ret = 0;

    if ((Save_ProgressByte_8009648C(1) >= 2) || (Mechanism_GetState_8005BB7C(1) >= 2)) {
        ret = 1;
    }

    return ret;
}
