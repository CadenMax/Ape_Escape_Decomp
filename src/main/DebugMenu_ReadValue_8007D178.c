#include "ctx.h"

/* The caller supplies one of the four supported scalar types. */
s32 DebugMenu_ReadValue_8007D178(void *ptr, s32 type) {
    switch (type) {
    case 0:
        return *(s8 *)ptr;
    case 1:
        return *(s16 *)ptr;
    case 2:
        return *(s32 *)ptr;
    case 3:
        return *(u8 *)ptr;
    }
}
