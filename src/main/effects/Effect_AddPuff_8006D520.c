#include "ctx.h"

typedef struct Unk800BAE60 {
    u8 unk0[6];
    u8 life;                            // 0x06 frames left (9 at spawn)
    u8 type;                            // 0x07 variant 0/1/2 (1 holds still, 2 smaller)
} Unk800BAE60;

extern Unk800BAE60 D_800BAE60_puffs[32];
extern u8 D_800B1C20_puffNext;

// Adds a puff {pos, type 9, variant} to the 32-slot ring D_800BAE60_puffs drawn by Effect_UpdatePuffs_8006D608. Wrapped by Effect_SpawnPuff_8006D5A8 (0), Effect_SpawnPuffStill_8006D5C8 (1) and Effect_SpawnPuffSmall_8006D5E8 (2).
void Effect_AddPuff_8006D520(Unk800BAE60 *pos, s32 variant) {
    *(D_800B1C20_puffNext + D_800BAE60_puffs) = *pos;
    (D_800B1C20_puffNext + D_800BAE60_puffs)->life = 9;
    (D_800B1C20_puffNext + D_800BAE60_puffs)->type = variant;
    D_800B1C20_puffNext = (D_800B1C20_puffNext + 1) % 32;
}
