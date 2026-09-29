#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 pad1[0xAF];
} UnkStruct_800B4E00;

typedef struct {
    u8 pad0[4];
    s16 unk4;
    s16 unk6;
    UnkStruct_800B4E00 *unk8;
} UnkStruct_800E6990;

extern UnkStruct_800E6990 D_800E6990_cameraCtl;
extern UnkStruct_800B4E00 *D_800B4E00_cameras;

void func_80046DCC(s32 arg0) {
    D_800E6990_cameraCtl.unk4 = arg0;
    D_800E6990_cameraCtl.unk6 = D_800B4E00_cameras[arg0].unk0;
    D_800E6990_cameraCtl.unk8 = &D_800B4E00_cameras[arg0];
}
