#include "ctx.h"

typedef struct {
    s16 type;
    s16 value;
} Unk800335F0;

extern s32 Mechanism_GetInfo_8005B7DC(s32, Unk800335F0 *);

// Spawn-entry state gate for edge flags 0x40/0x80: looks up entry id (Mechanism_GetInfo_8005B7DC) and returns 1 when its {type, value} pair is in the "open" set (type 1: 0/5, 0x65: 0/1/5, 6: 3, 9/0x11/0x18: >0, 0x31: 0, others: 2).
s32 Monkey_LinkMechanismOpen_800335F0(s32 id) {
    Unk800335F0 info;

    if (Mechanism_GetInfo_8005B7DC(id, &info) != -1) {
        switch (info.type) {
        case 1:
            if ((info.value == 0) || (info.value == 5)) {
                return 1;
            }
            break;
        case 0x65:
            if ((info.value == 0) || (info.value == 1) || (info.value == 5)) {
                return 1;
            }
            break;
        case 6:
            if (info.value == 3) {
                return 1;
            }
            break;
        case 0:
        case 10:
        default:
            if (info.value == 2) {
                return 1;
            }
            break;
        case 9:
        case 0x11:
        case 0x18:
            if (info.value > 0) {
                return 1;
            }
            break;
        case 0x31:
            if (info.value == 0) {
                return 1;
            }
            break;
        }
    }

    return 0;
}
