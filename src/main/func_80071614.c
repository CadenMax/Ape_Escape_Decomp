#include "ctx.h"

typedef struct {
    char pad[0x144];
    s32 unk144;
    u8 pad2[1];
    u8 unk149;
} Struct800BBD10;

typedef struct {
    char pad[0x20];
    s32 unk20;
} Struct800F4E70;

extern Struct800BBD10 D_800BBD10;
extern Struct800F4E70 D_800F4E70;
extern void Mem_Sfree_8008C144(s32 a0);

void func_80071614(void) {
    Mem_Sfree_8008C144(D_800BBD10.unk144);
    D_800BBD10.unk149 = 0;
    D_800F4E70.unk20 = D_800F4E70.unk20 | 0x10;
}
