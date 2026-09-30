#include "ctx.h"

typedef struct Unk8013FD24 {
    u8 unk0[7];
    u8 unk7;
    u8 unk8[4];
} Unk8013FD24;

extern Unk8013FD24 *D_8013FD24_enemyShots;

void GalaxyMonkey_ClearEnemyShots_801394E4(void) {
    Unk8013FD24 *ptr;
    s32 i;

    ptr = D_8013FD24_enemyShots;
    for (i = 0x1F; i >= 0; i--) {
        ptr->unk7 = 0;
        ptr++;
    }
}
