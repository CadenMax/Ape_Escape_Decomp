#include "ctx.h"

typedef struct Unk8004BD74 {
    u16 unk0;
    u16 unk2;
    u8 pad[0x2C];
} Unk8004BD74;

typedef struct D_800E6990_s {
    u16 unk0;
    u8 pad[0x4A];
    Unk8004BD74 *unk4C;
} D_800E6990_s;

extern D_800E6990_s D_800E6990_cameraCtl;

void func_8004BD74(s32 arg0) {
    if ((s32) D_800E6990_cameraCtl.unk0 >= arg0) {
        D_800E6990_cameraCtl.unk4C[arg0].unk2 |= 0x6000;
    }
}
