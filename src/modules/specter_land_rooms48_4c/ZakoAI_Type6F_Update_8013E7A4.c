#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern void ZakoAI_Type6F_UpdateSpawned_8013E52C(void);
extern void ZakoAI_Type6F_UpdatePlaced_8013E214(void);

// ZAKO type 0x6F: a flier that circles Spike for 0xF0 frames with a hit sphere, trailing effect 0x2B. Room 0x4C uses the spawned form (from type 0x55), other rooms the placed form that appears when Spike comes in range.
void ZakoAI_Type6F_Update_8013E7A4(void) {
    if (D_800EC410_game.room == 0x4C) {
        ZakoAI_Type6F_UpdateSpawned_8013E52C();
    } else {
        ZakoAI_Type6F_UpdatePlaced_8013E214();
    }
}
