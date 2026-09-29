#include "ctx.h"

typedef struct {
    char pad[0x2C];
    s16 unk2C;
} Struct800E6990;

extern volatile Struct800E6990 D_800E6990_cameraCtl;
extern s32 func_8002FB10(u16 arg0);

void func_80046DA0(s16 arg0) {
    D_800E6990_cameraCtl.unk2C = arg0;
    func_8002FB10(arg0 & 0xFFFF);
}
