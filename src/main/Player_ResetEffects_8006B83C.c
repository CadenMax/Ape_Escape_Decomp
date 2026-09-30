#include "ctx.h"

typedef struct {
    /* 0x0 */ u8 unk0;
    /* 0x1 */ u8 unk1;
    /* 0x2 */ u8 unk2;
    /* 0x3 */ u8 unk3;
    /* 0x4 */ u8 pad4[2];
    /* 0x6 */ u16 unk6;
} D_800BAE38_t;

extern D_800BAE38_t D_800BAE38_waterFx;
extern s32 D_800BAE30;

// // Clears the player effect state D_800BAE38_waterFx (splash counters, in-water flag, hurt-effect kind/timer) and D_800BAE30. Called by Effects_Init.
void Player_ResetEffects_8006B83C(void) {
    D_800BAE38_waterFx.unk0 = 0;
    D_800BAE38_waterFx.unk1 = 0;
    D_800BAE38_waterFx.unk3 = 0;
    D_800BAE38_waterFx.unk6 = 0;
    D_800BAE30 = 0;
}
