#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 pad2[0x21];
    u8 unk23;
    u8 unk24;
    u8 unk25;
} UnkStruct80084C44;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
} UnkColor;

extern UnkColor D_800B2A10[];

void func_80084C44(UnkStruct80084C44 *arg0, s32 arg1) {
    register UnkColor *temp __asm__("$3");
    u8 c;

    __asm__ volatile("lui $3, %hi(D_800B2A10)");
    c = arg0->unk1;
    __asm__ volatile("addiu $3, $3, %lo(D_800B2A10)");
    arg0->unk1 = c | 0x10;
    arg0->unk23 = temp[arg1].unk0;
    arg0->unk24 = temp[arg1].unk1;
    arg0->unk25 = temp[arg1].unk2;
}
