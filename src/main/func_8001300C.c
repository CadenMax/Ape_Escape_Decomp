#include "ctx.h"

typedef struct {
    /* 0x000 */ u8 unk0[40][4];
    /* 0x0A0 */ u8 unkA0[4];
    /* 0x0A4 */ s16 unkA4[40];
    /* 0x0F4 */ u8 unkF4[0x7C];
    /* 0x170 */ u32 unk170;
} Unk800E53E0;

typedef struct {
    /* 0x0 */ u8 unk0;
    /* 0x1 */ u8 unk1;
    /* 0x2 */ u8 unk2[2];
    /* 0x4 */ u8 unk4;
    /* 0x5 */ u8 unk5;
    /* 0x6 */ u8 unk6;
    /* 0x7 */ u8 unk7;
} Unk800E5390;

extern Unk800E53E0 D_800E53E0;
extern Unk800E5390 D_800E5390;
extern s32 D_800A8B38_demoPlaying;

void func_8001300C(void) {
    u32 idx;
    u8 *p;

    idx = (D_800E53E0.unk170 + 1) % 40;
    p = D_800E53E0.unk0[idx];
    if (D_800A8B38_demoPlaying == 0) {
        if (D_800E5390.unk1 != 0x73) {
            D_800E5390.unk4 = 0x80;
            D_800E5390.unk5 = 0x80;
            D_800E5390.unk6 = 0x80;
            D_800E5390.unk7 = 0x80;
        }
        p[0] = D_800E5390.unk4 + 0x80;
        p[1] = 0x7F - D_800E5390.unk5;
        p[2] = D_800E5390.unk6 + 0x80;
        p[3] = 0x7F - D_800E5390.unk7;
        D_800E53E0.unkA4[idx] = 0;
        D_800E53E0.unk170 = idx;
    }
}
