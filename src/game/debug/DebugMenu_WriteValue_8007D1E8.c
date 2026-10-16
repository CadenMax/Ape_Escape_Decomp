#include "ctx.h"

void DebugMenu_WriteValue_8007D1E8(void *addr, s32 value, s32 type) {
    switch (type) {
    case 0:
        *(u8 *)addr = value;
        break;
    case 1:
        *(s16 *)addr = value;
        break;
    case 2:
        *(s32 *)addr = value;
        break;
    case 3:
        *(u8 *)addr = value;
        break;
    }
}
