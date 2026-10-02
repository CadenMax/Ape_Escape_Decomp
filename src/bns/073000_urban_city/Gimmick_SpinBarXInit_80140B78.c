#include "ctx.h"

typedef struct Unk80140B78 {
    s8 unk0[6];
    s16 angle;                          // 0x06 bar angle, zeroed at init
} Unk80140B78;

s32 Gimmick_SpinBarXInit_80140B78(Unk80140B78 *arg0) {
    arg0->angle = 0;
    return 0;
}
