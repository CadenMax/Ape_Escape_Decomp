#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    s16 unk2;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
    s16 unk8;
    s16 unkA;
} Struct_800E0880;

extern Struct_800E0880 D_800E0880_countdown;

// // Loads the Specter Coin sprite (u 0xC0, v 0x80, 0x3E x 0x3E, tpage 0x7E2D, clut 0x1B, 24 frames) into the countdown banner D_800E0880_countdown that Countdown_Draw zooms; Items_Update calls it on a type-4 pickup.
void Countdown_SetCoin_80098478(void) {
    D_800E0880_countdown.unk0 = 1;
    D_800E0880_countdown.unk1 = 0x18;
    D_800E0880_countdown.unk2 = 0xFA;
    D_800E0880_countdown.unk4 = 0xC0;
    D_800E0880_countdown.unk5 = 0x80;
    D_800E0880_countdown.unk6 = 0x3E;
    D_800E0880_countdown.unk7 = 0x3E;
    D_800E0880_countdown.unk8 = 0x7E2D;
    D_800E0880_countdown.unkA = 0x1B;
}
