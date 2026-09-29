#include "ctx.h"

typedef struct {
    u8 pad0[0x10];
    u16 unk10;
    u16 unk12;
    u16 unk14;
} Struct_800E6990;

extern Struct_800E6990 D_800E6990_cameraCtl;

void func_80047740(s32 arg0, s32 arg1, s32 arg2) {
    D_800E6990_cameraCtl.unk10 = (u16) (D_800E6990_cameraCtl.unk10 + arg0);
    D_800E6990_cameraCtl.unk12 = (u16) (D_800E6990_cameraCtl.unk12 + arg1);
    D_800E6990_cameraCtl.unk14 = (u16) (D_800E6990_cameraCtl.unk14 + arg2);
}
