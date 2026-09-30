#include "ctx.h"

typedef struct {
    s32 unk0;
    s32 unk4[29];
} Struct8013F458;

extern Struct8013F458 D_8013F458_enemies[16];
extern s32 D_8013FC30;

void GalaxyMonkey_ClearEnemies_8013A2DC(void) {
    s32 i;

    for (i = 15; i >= 0; i--) {
        D_8013F458_enemies[i].unk0 = 0;
    }
    D_8013FC30 = 0;
}
