#include "ctx.h"

typedef struct {
    s8 state;                           // 0 free, 3 flying, 1 ended (Projectile_End), 2 timed out; 1 and 2 are freed next frame
    s8 unk1[0x33];
} Struct800F5440;

extern Struct800F5440 D_800F5440_projectiles[];
extern void PlayerShots_Clear_80085300(void);

void Projectiles_Init_80084B30(void) {
    s32 i;

    for (i = 31; i >= 0; i--) {
        D_800F5440_projectiles[i].state = 0;
    }
    PlayerShots_Clear_80085300();
}
