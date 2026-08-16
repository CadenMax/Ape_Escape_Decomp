#include "ctx.h"

typedef struct {
    char pad0[0x60];
    s16 unk60;
    char pad1[2];
    s16 unk64;
    char pad2[0x108 - 0x66];
    s32 unk108;
    char pad3[4];
    s32 unk110;
} UnkStruct_800EC2A0;

extern UnkStruct_800EC2A0 D_800EC2A0;

void func_80066148(void) {
    D_800EC2A0.unk108 = D_800EC2A0.unk108 + (D_800EC2A0.unk60 << 5);
    D_800EC2A0.unk110 = D_800EC2A0.unk110 + (D_800EC2A0.unk64 << 5);
}
