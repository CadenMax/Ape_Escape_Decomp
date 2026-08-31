#include "ctx.h"

extern short D_80137838;
extern short D_8013783A;
extern void func_801375DC(void);

s32 func_801374FC(void) {
    switch (D_80137838) {
    case 0:
        func_801375DC();
        D_8013783A--;
        if (D_8013783A < 0) {
            D_80137838 = 1;
            D_8013783A = 0;
        }
        break;
    case 1:
        break;
    case 2:
    case 3:
        func_801375DC();
        D_8013783A++;
        if (D_8013783A >= 0x1F) {
            D_80137838 = 1;
            D_8013783A = 0;
            return -1;
        }
        break;
    }
    return 0;
}
