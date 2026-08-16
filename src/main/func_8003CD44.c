#include "ctx.h"

extern void func_80033E10(void);
extern void func_80033E6C(s16 arg0);

void func_8003CD44(s32 arg0) {
    switch (arg0) {
    case 0:
    case 5:
        func_80033E6C(arg0);
        break;
    case 1:
        func_80033E10();
        break;
    }
}
