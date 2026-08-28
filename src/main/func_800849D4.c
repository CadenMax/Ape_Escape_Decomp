#include "ctx.h"

typedef struct Struct80084990 {
    u8 unk0;
    u8 unk1;
} Struct80084990;

extern Struct80084990 *func_800963C8(void);

s32 func_800849D4(s32 arg0) {
    Struct80084990 *p;
    s32 i;

    p = func_800963C8();
    for (i = 0; i < 0x80; i++) {
        if (p[i].unk0 == 0xFF) {
            break;
        }
        if (p[i].unk0 == (arg0 & 0xFFFF)) {
            return 1;
        }
    }
    return 0;
}
