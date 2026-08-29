#include "ctx.h"

typedef struct Unk8013D3B8 {
    char unk00[0x1E];
    u16 unk1E;
    char unk20[0x4];
    u16 unk24;
    char unk26[0x6];
    u16 unk2C;
    char unk2E[0x32];
    s16 unk60;
    char unk62[0x2];
    s16 unk64;
} Unk8013D3B8;

typedef struct Unk800E7860 {
    char unk00[0x8];
    s16 unk08;
    s16 unk0A;
    s16 unk0C;
} Unk800E7860;

extern Unk800E7860 D_800E7860;

void func_8013D3B8(Unk8013D3B8 *arg0) {
    D_800E7860.unk0A = arg0->unk1E - 0xB4;
    D_800E7860.unk08 = arg0->unk24 + (-(arg0->unk60 * 150) >> 12);
    D_800E7860.unk0C = arg0->unk2C + (-(arg0->unk64 * 150) >> 12);
}
