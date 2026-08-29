#include "ctx.h"

typedef struct {
    u8 pad[0x1E];
    u16 unk1E;
    u8 pad20[4];
    u16 unk24;
    u8 pad26[6];
    u16 unk2C;
} Unk8013D3D0;

extern s16 D_800E7860[];

void func_8013D3D0(Unk8013D3D0 *arg0) {
    D_800E7860[5] = arg0->unk1E - 0xAA;
    D_800E7860[4] = arg0->unk24;
    D_800E7860[6] = arg0->unk2C;
}
