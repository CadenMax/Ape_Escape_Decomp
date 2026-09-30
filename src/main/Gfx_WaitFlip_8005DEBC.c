#include "ctx.h"

typedef struct Unk800B9880 {
    u16 unk0;
    u16 unk2;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Unk800B9880;

extern Unk800B9880 D_800B9880_vsyncFlip;
extern void func_8002E540(s32);
extern void func_800286EC(s32);

void Gfx_WaitFlip_8005DEBC(void) {
    while (D_800B9880_vsyncFlip.unk2 != 0) {
        func_8002E540(0);
    }
    func_800286EC(0);
}
