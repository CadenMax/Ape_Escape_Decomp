#include "ctx.h"

typedef struct Unk8013F458 {
    s32 unk00;
    u8 pad[0x74];
} Unk8013F458;

extern Unk8013F458 D_8013F458_enemies[16];

s32 GalaxyMonkey_CountEnemies_8013B538(void) {
    Unk8013F458 *p;
    s32 count;
    s32 i;

    p = D_8013F458_enemies;
    count = 0;
    for (i = 0xF; i >= 0; i--) {
        if (p->unk00 != 0) {
            count++;
        }
        p++;
    }
    return count;
}
