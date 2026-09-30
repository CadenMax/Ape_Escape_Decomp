#include "ctx.h"
#include "zako.h"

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

extern void func_80051E54(Zako *);

void func_80051EB8(Zako *arg0, s32 arg1) {
    if (arg1 != 0) {
        D_800EC410.unk8168++;
    }
    arg0->unk5E = 1;
    arg0->flags.w &= ~0x10;
    func_80051E54(arg0);
    if (arg0->spawner != 0xFF) {
        D_800E7894[arg0->spawner].unk16 = 0;
    }
}
