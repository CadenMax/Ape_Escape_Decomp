#include "ctx.h"

typedef struct {
    /* 0x0 */ u8 unk0;
    /* 0x1 */ u8 unk1;
    /* 0x2 */ u8 unk2;
    /* 0x3 */ u8 unk3;
    /* 0x4 */ u8 pad4[2];
    /* 0x6 */ u16 unk6;
} D_800BAE38_t;

extern D_800BAE38_t D_800BAE38;
extern s32 D_800BAE30;

// // Clears the water-splash state D_800BAE38 and D_800BAE30. Called by Effects_Init.
void func_8006B83C(void) {
    D_800BAE38.unk0 = 0;
    D_800BAE38.unk1 = 0;
    D_800BAE38.unk3 = 0;
    D_800BAE38.unk6 = 0;
    D_800BAE30 = 0;
}
