#include "ctx.h"

void DebugMenu_WriteValue_8007D1E8(void *arg0, s32 arg1, s32 arg2) {
    switch (arg2) {
    case 0:
        *(u8 *)arg0 = arg1;
        break;
    case 1:
        *(s16 *)arg0 = arg1;
        break;
    case 2:
        *(s32 *)arg0 = arg1;
        break;
    case 3:
        *(u8 *)arg0 = arg1;
        break;
    }
}
