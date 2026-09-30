#include "ctx.h"

typedef struct Unk800BAE60 {
    u8 unk0[6];
    u8 unk6;
    u8 unk7;
} Unk800BAE60;

extern Unk800BAE60 D_800BAE60[32];
extern u8 D_800B1C20;

// // Adds a smoke puff {pos, type 9, variant arg1} to the 32-slot ring D_800BAE60 drawn by func_8006D608. Wrapped by func_8006D5A8 (0), func_8006D5C8 (1) and func_8006D5E8 (2).
void Effect_AddSmoke_8006D520(Unk800BAE60 *arg0, s32 arg1) {
    *(D_800B1C20 + D_800BAE60) = *arg0;
    (D_800B1C20 + D_800BAE60)->unk6 = 9;
    (D_800B1C20 + D_800BAE60)->unk7 = arg1;
    D_800B1C20 = (D_800B1C20 + 1) % 32;
}
