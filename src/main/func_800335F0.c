#include "ctx.h"

typedef struct {
    s16 type;
    s16 value;
} Unk800335F0;

extern s32 func_8005B7DC(s32, Unk800335F0 *);

s32 func_800335F0(s32 arg0) {
    Unk800335F0 sp10;

    if (func_8005B7DC(arg0, &sp10) != -1) {
        switch (sp10.type) {
        case 1:
            if ((sp10.value == 0) || (sp10.value == 5)) {
                return 1;
            }
            break;
        case 0x65:
            if ((sp10.value == 0) || (sp10.value == 1) || (sp10.value == 5)) {
                return 1;
            }
            break;
        case 6:
            if (sp10.value == 3) {
                return 1;
            }
            break;
        case 0:
        case 10:
        default:
            if (sp10.value == 2) {
                return 1;
            }
            break;
        case 9:
        case 0x11:
        case 0x18:
            if (sp10.value > 0) {
                return 1;
            }
            break;
        case 0x31:
            if (sp10.value == 0) {
                return 1;
            }
            break;
        }
    }
    return 0;
}
