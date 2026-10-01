#include "ctx.h"

typedef struct {
    s8 unk0;
    s8 unk1[0x33];
} Struct800F5440;

extern Struct800F5440 D_800F5440_projectiles[];
extern void PlayerShots_Clear_80085300(void);

void Projectiles_Init_80084B30(void) {
    s32 i;

    for (i = 31; i >= 0; i--) {
        D_800F5440_projectiles[i].unk0 = 0;
    }
    PlayerShots_Clear_80085300();
}
