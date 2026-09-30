#include "ctx.h"

typedef struct Obj {
    u8 unk0[7];
    u8 unk7;
    u8 unk8[4];
} Obj;

extern Obj *D_8013FD20_playerShots;

void GalaxyMonkey_ClearPlayerShots_801394C0(void) {
    Obj *p;
    s32 i;

    p = D_8013FD20_playerShots;
    for (i = 0x17; i >= 0; i--) {
        p->unk7 = 0;
        p++;
    }
}
