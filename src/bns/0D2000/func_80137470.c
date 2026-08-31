#include "ctx.h"

extern short D_801391A8;
extern int func_801374DC(void);
extern void func_801378C4(void);

int func_80137470(void) {
    switch (D_801391A8) {
    case 0:
        break;
    case 1:
        if (func_801374DC() < 0) {
            return -1;
        }
        break;
    case 2:
        func_801378C4();
        break;
    }
    return 0;
}
