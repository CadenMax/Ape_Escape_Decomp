#include "ctx.h"

typedef struct Unk800BAE60 {
    u8 unk0[6];
    u8 life;                            // 0x06 frames left (9 at spawn)
    u8 type;                            // 0x07 variant 0/1/2 (1 holds still, 2 smaller)
} Unk800BAE60;

extern Unk800BAE60 D_800BAE60_smokePuffs[32];
extern u8 D_800B1C20_smokeNext;

// Adds a smoke puff {pos, type 9, variant} to the 32-slot ring D_800BAE60_smokePuffs drawn by Effect_UpdateSmoke_8006D608. Wrapped by Effect_SpawnSmoke_8006D5A8 (0), Effect_SpawnSmokeStill_8006D5C8 (1) and Effect_SpawnSmokeSmall_8006D5E8 (2).
void Effect_AddSmoke_8006D520(Unk800BAE60 *pos, s32 variant) {
    *(D_800B1C20_smokeNext + D_800BAE60_smokePuffs) = *pos;
    (D_800B1C20_smokeNext + D_800BAE60_smokePuffs)->life = 9;
    (D_800B1C20_smokeNext + D_800BAE60_smokePuffs)->type = variant;
    D_800B1C20_smokeNext = (D_800B1C20_smokeNext + 1) % 32;
}
