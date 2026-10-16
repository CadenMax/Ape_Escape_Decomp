#include "ctx.h"

typedef struct Unk8013E730 {
    u8 unk00[0x1C];
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 unk2E[0x73 - 0x2E];
    u8 unk73;
    u8 unk74[0x10];
} Unk8013E730;

extern s32 D_80142798_loopSE;

void FinalGet_LoopSEInit_8013D9A8(Unk8013E730 *unused) {
    D_80142798_loopSE = -1;
}
