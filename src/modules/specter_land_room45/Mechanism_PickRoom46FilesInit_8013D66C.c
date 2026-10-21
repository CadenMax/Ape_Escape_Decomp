#include "ctx.h"

extern s32 Save_ProgressByte_8009648C(s32);
extern s32 Room_SetRoom46Files_80010CDC(s32);

s32 Mechanism_PickRoom46FilesInit_8013D66C(void) {
    if (Save_ProgressByte_8009648C(8) == 5) {
        Room_SetRoom46Files_80010CDC(1);
    } else {
        Room_SetRoom46Files_80010CDC(0);
    }

    return 0;
}
