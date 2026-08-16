#include "ctx.h"

extern void func_80064268(s32 arg0);
extern s32 func_800656F4(void);
extern u16 D_800EC2FE;

void func_80067A7C(void) {
    if (func_800656F4()) {
        switch (D_800EC2FE) {
        case 0: func_80064268(1); break;
        case 3: func_80064268(4); break;
        case 5: func_80064268(7); break;
        case 0x13: func_80064268(0x14); break;
        }
    } else {
        switch (D_800EC2FE) {
        case 1: func_80064268(0); break;
        case 4: func_80064268(3); break;
        case 7: func_80064268(5); break;
        case 0x14: func_80064268(0x13); break;
        }
    }
}
