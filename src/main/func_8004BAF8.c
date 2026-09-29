#include "ctx.h"

typedef struct Unk8004BAF8 {
    u8 unk0[0x84];
    s32 unk84;
    s16 unk88;
    s16 unk8A;
    u8 unk8C;
    u8 unk8D;
    s8 unk8E;
    u8 unk8F;
    u8 pad[0x20];
} Unk8004BAF8;

typedef struct Unk28 {
    s16 unk0;
    u16 unk2;
    u8 pad[0x24];
} Unk28;

typedef struct Unk800E6990 {
    u8 unk0[0x50];
    s32 unk50;
    s32 unk54;
    Unk28 *unk58;
    Unk28 *unk5C;
} Unk800E6990;

extern Unk8004BAF8 *D_800B4E00_cameras;
extern Unk800E6990 D_800E6990_cameraCtl;

void func_8004BAF8(s32 arg0, s32 arg1, s8 arg2, s32 arg3) {
    Unk8004BAF8 *p;
    s32 var;

    p = &D_800B4E00_cameras[arg0];
    p->unk8E = arg2;
    p->unk8A = 0;
    p->unk88 = 0;
    if (arg3 == 0) {
        var = D_800E6990_cameraCtl.unk50 + D_800E6990_cameraCtl.unk58[arg1].unk2;
    } else {
        var = D_800E6990_cameraCtl.unk54 + D_800E6990_cameraCtl.unk5C[arg1].unk2;
    }
    p->unk84 = var;
}
