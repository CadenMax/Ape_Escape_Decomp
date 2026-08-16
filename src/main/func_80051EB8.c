#include "ctx.h"

typedef struct UnkStruct80051EB8 {
    u8 pad0[0x5E];
    s16 unk5E;
    u8 pad60[0xCC - 0x60];
    u8 unkCC;
    u8 padCD[0xE0 - 0xCD];
    s32 unkE0;
} UnkStruct80051EB8;

typedef struct UnkEntry80051EB8 {
    u8 pad0[0x16];
    u8 unk16;
    u8 pad17[0x9];
} UnkEntry80051EB8;

typedef struct UnkGlobal80051EB8 {
    u8 pad0[0x8168];
    u16 unk8168;
} UnkGlobal80051EB8;

extern UnkGlobal80051EB8 D_800EC410;
extern UnkEntry80051EB8 *D_800E7894;

extern void func_80051E54(UnkStruct80051EB8 *);

void func_80051EB8(UnkStruct80051EB8 *arg0, s32 arg1) {
    if (arg1 != 0) {
        D_800EC410.unk8168++;
    }
    arg0->unk5E = 1;
    arg0->unkE0 &= ~0x10;
    func_80051E54(arg0);
    if (arg0->unkCC != 0xFF) {
        D_800E7894[arg0->unkCC].unk16 = 0;
    }
}
