#include "ctx.h"
#include "effect.h"

extern WaterEffect D_800BAE38_playerEffect;
extern int D_800EC398_playerColourTarget;

// Starts the hurt effect of kind n (D_800BAE38_playerEffect.hurtKind = n, hurtTimer = 50 frames); kind 1 sets colourTarget D_800EC398_playerColourTarget to 0xFF0000, kinds 2/3 to 0. From Player_HandleContact (0x300 -> 1, 0x200 -> 2, 0x400 -> 3) and Player_Update's hazard surfaces 1-3.
void Player_StartHurtEffect_8006C348(int kind) {
    WaterEffect *p = &D_800BAE38_playerEffect;

    p->hurtKind = kind;
    p->hurtTimer = 0x32;

    switch (kind) {
    case 2:
    case 3:
        D_800EC398_playerColourTarget = 0;
        break;
    case 1:
        D_800EC398_playerColourTarget = 0xFF0000;
        break;
    default:
        kind = 0; // dead store, but it shapes the switch code; needed for the byte match
        break;
    }
}
