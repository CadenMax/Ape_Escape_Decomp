#include "ctx.h"

typedef struct {
    char pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char pad30[0x30];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    s16 unk66;
    s16 unk68;
    s16 unk6A;
    s16 unk6C;
} Unk8013FDB0;

extern u8 D_8013FC55;
extern Unk8013FDB0 D_8013FDB0;
extern s16 D_8013F442;

void GalaxyMonkey_HowToInitShip_8013D560(void) {
    D_8013FC55 = 3;
    D_8013FDB0.unk2C = 0xA40;
    D_8013FDB0.unk62 = 0x1000;
    D_8013FDB0.unk6C = 0x1000;
    D_8013FDB0.unk24 = 0;
    D_8013FDB0.unk28 = 0;
    D_8013FDB0.unk60 = 0;
    D_8013FDB0.unk64 = 0;
    D_8013FDB0.unk68 = 0;
    D_8013FDB0.unk6A = 0;
    D_8013F442 = 1;
}
