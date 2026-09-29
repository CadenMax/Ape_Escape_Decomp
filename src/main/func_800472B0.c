#include "ctx.h"

typedef struct Unk4E00 {
    u8 unk0;
    u8 pad1[0x92];
    u8 unk93;
    u8 pad94[0x1C];
} Unk4E00;

typedef struct UnkSlot {
    u16 unk0;
    u16 unk2;
    u8 pad4[0x2C];
} UnkSlot;

typedef struct Unk6990 {
    u8 pad0[2];
    s16 unk2;
    u16 unk4;
    u8 pad6[6];
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 padF[0xC];
    u8 unk1B;
    u8 pad1C[0x25];
    u8 unk41;
    u8 pad42[0xA];
    UnkSlot *unk4C;
} Unk6990;

extern Unk4E00 *D_800B4E00_cameras;
extern Unk6990 D_800E6990_cameraCtl;

void func_800472B0(s32 arg0) {
    Unk4E00 *p;

    p = &D_800B4E00_cameras[arg0];
    if (D_800E6990_cameraCtl.unk41 != 0) {
        D_800E6990_cameraCtl.unk41 = 0;
    }
    if (p->unk93 != 0xFF) {
        D_800E6990_cameraCtl.unk4C[p->unk93].unk2 &= 0xFFF0;
    }
    D_800E6990_cameraCtl.unk2--;
    if ((u32)(p->unk0 - 4) < 2U && D_800E6990_cameraCtl.unk1B == arg0) {
        D_800E6990_cameraCtl.unk1B = 0xFF;
        D_800E6990_cameraCtl.unkC = 0;
        D_800E6990_cameraCtl.unkD = 0xFF;
    }
    if (D_800E6990_cameraCtl.unk4 == arg0) {
        D_800E6990_cameraCtl.unkE = arg0;
    }
    p->unk0 = 0;
}
