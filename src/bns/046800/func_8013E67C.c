#include "ctx.h"

typedef struct Entity {
    char unk00[0x46];
    s16 unk46;
    char unk48[0xE0 - 0x48];
    s32 unkE0;
} Entity;

extern s32 Spike_IsWithinBoxXYZ_80056ECC(Entity *arg0, s32 arg1);

void func_8013E67C(Entity *arg0) {
    if (Spike_IsWithinBoxXYZ_80056ECC(arg0, 0x96) != 0) {
        arg0->unk46 = -0x3C;
    } else {
        arg0->unk46 = 0x3C;
    }
    if (Spike_IsWithinBoxXYZ_80056ECC(arg0, 0x64) != 0) {
        arg0->unkE0 |= 0x80;
    } else {
        arg0->unkE0 &= ~0x80;
    }
}
